"""Runs the editor with prepared input: python test.py <path to the editor>."""

import subprocess
import sys
import tempfile
from pathlib import Path

APPEND, NEW_LINE, SAVE, LOAD, PRINT, INSERT, SEARCH = range(1, 8)
DELETE, COPY, CUT, PASTE, UNDO, REDO, EXIT = range(8, 15)

# name, input lines, expected text, expected messages, files that exist before the start
TESTS = [
    ("append and new line", [APPEND, "one", APPEND, " two", NEW_LINE, APPEND, "three"], "one two\nthree\n", [], {}),
    ("insert with replacement", [APPEND, "abcdef", INSERT, 0, 2, "XY"], "abXYef\n", [], {}),
    ("replacement longer than the line", [APPEND, "abc", INSERT, 0, 2, "XYZ"], "abXYZ\n", [], {}),
    ("delete", [APPEND, "abcdef", DELETE, 0, 1, 2], "adef\n", [], {}),
    ("copy and paste", [APPEND, "abc", COPY, 0, 0, 2, PASTE, 0, 3], "abcab\n", ["copied from line 0: ab"], {}),
    ("cut and paste", [APPEND, "abcdef", CUT, 0, 0, 2, PASTE, 0, 2], "cdabef\n", [], {}),
    ("paste from an empty clipboard", [PASTE], "\n", ["Clipboard is empty"], {}),
    ("search", [APPEND, "hello", NEW_LINE, APPEND, "world", SEARCH, "wor"], "hello\nworld\n", ["[Line 1]: world"], {}),
    ("search without matches", [APPEND, "hello", SEARCH, "xyz"], "hello\n", ["No matches found for 'xyz'"], {}),
    ("undo and redo", [APPEND, "a", APPEND, "b", UNDO, UNDO, REDO], "a\n", [], {}),
    ("undo keeps three steps", [APPEND, "a", APPEND, "b", APPEND, "c", APPEND, "d", UNDO, UNDO, UNDO, UNDO],
     "a\n", ["No previous command"], {}),
    ("new edit clears redo", [APPEND, "a", UNDO, APPEND, "b", REDO], "b\n", ["No future command"], {}),
    ("failed command is not an undo step", [APPEND, "abc", DELETE, 99, UNDO], "\n", ["Invalid line index"], {}),
    ("failed command keeps redo", [APPEND, "abc", UNDO, DELETE, 99, REDO], "abc\n", ["Redo done"], {}),
    ("load", [APPEND, "old", LOAD, "in.txt"], "new\nlines\n", ["Total rows: 2"], {"in.txt": "new\nlines\n"}),
    ("undo after load", [APPEND, "old", LOAD, "in.txt", UNDO], "old\n", [], {"in.txt": "new\n"}),
    ("load an empty file", [APPEND, "old", LOAD, "in.txt"], "\n", ["Total rows: 1"], {"in.txt": ""}),
    ("load a file without the last newline", [LOAD, "in.txt"], "a\nb\n", [], {"in.txt": "a\nb"}),
    ("missing file keeps the text", [APPEND, "old", LOAD, "no.txt"], "old\n", ["Could not open file"], {}),
    ("long line in a file stays one line", [LOAD, "in.txt"], "b" * 5000 + "\n", ["Total rows: 1"], {"in.txt": "b" * 5000}),
    ("long typed line", [APPEND, "a" * 5000], "a" * 5000 + "\n", [], {}),
    ("end of a long line is not a command", [APPEND, "a" * 127 + "14"], "a" * 127 + "14\n", [], {}),
    ("long file name", [APPEND, "a", SAVE, "n" * 5000], "a\n", ["Could not create file"], {}),
    ("file name with a space", [LOAD, "my file.txt"], "ok\n", [], {"my file.txt": "ok\n"}),
    ("negative number of characters", [APPEND, "abc", DELETE, 0, 0, -100000, CUT, 0, 0, -1, COPY, 0, 0, -1],
     "abc\n", ["Invalid number of characters"] * 3, {}),
    ("too many characters", [APPEND, "abc", DELETE, 0, 1, 3, CUT, 0, 1, 2147483647], "abc\n",
     ["Invalid number of characters"] * 2, {}),
    ("wrong positions", [APPEND, "abc", INSERT, -1, INSERT, 1, INSERT, 0, 4, INSERT, 0, -1], "abc\n",
     ["Invalid line index"] * 2 + ["Invalid symbol index"] * 2, {}),
    ("not a number", ["abc", "", "1x", "99999999999999999999", 77, APPEND, "a"], "a\n",
     ["Please enter a number"] * 4 + ["Unknown command"], {}),
]


def run_editor(path, folder, lines):
    data = "".join(f"{line}\n" for line in lines)
    return subprocess.run([path], input=data, capture_output=True, encoding="utf-8", timeout=30, cwd=folder)


def check(path, lines, text, messages, files):
    with tempfile.TemporaryDirectory() as folder:
        for name, content in files.items():
            Path(folder, name).write_text(content, encoding="utf-8")
        result = run_editor(path, folder, [*lines, SAVE, "result.txt", EXIT])
        if result.returncode or result.stderr:
            return f"exit code {result.returncode}\n{result.stderr}"
        saved = Path(folder, "result.txt").read_text(encoding="utf-8")
    if saved != text:
        return f"expected text {text[:200]!r}, got {saved[:200]!r}"
    position = 0
    for message in messages:
        position = result.stdout.find(message, position) + 1
        if position == 0:
            return f"no message {message!r} in the output"
    return None


def check_end_of_input(path):
    """Without the Exit command the editor must stop, not print the menu forever."""
    for lines in ([], [APPEND], [APPEND, "a"], [APPEND, "a", DELETE, 0]):
        if run_editor(path, None, lines).returncode:
            return f"failed after {lines}"
    return None


def main(path):
    path = str(Path(path).resolve())
    results = [(name, check(path, *test)) for name, *test in TESTS]
    results.append(("end of input", check_end_of_input(path)))
    for name, problem in results:
        print(f"[FAIL] {name}: {problem}" if problem else f"[OK]   {name}")
    failed = sum(problem is not None for _, problem in results)
    print(f"Passed {len(results) - failed} of {len(results)}")
    return 1 if failed else 0


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1]))
