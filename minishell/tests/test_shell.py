"""Black-box Bash comparisons plus interactive checks in an isolated PTY."""
import errno
import os
from pathlib import Path
import pty
import resource
import select
import signal
import subprocess
import tempfile
import time

SHELL = str(Path(__file__).resolve().parents[1] / "minishell")
ENV = {"PATH": "/usr/bin:/bin", "USER": "student", "LC_ALL": "C", "TERM": "dumb"}
CASES = [
    "", "\n", "   \n", "echo", "echo hello", "echo -n", "echo -n hello",
    "echo -nnn -n hello world", "echo -nnx yes", "echo a   b", "echo\talpha\tbeta",
    "echo '' end", 'echo "a  b"', 'echo "cat lol.c | cat > lol.c"',
    "echo '$USER'", 'echo "$USER"', """echo "'$USER'" """, """echo '"$USER"' """,
    "echo pre'$USER'post", 'echo pre"$USER"post', 'echo "$MISSING" end',
    "echo $MISSING end", "echo $", "echo a|cat", "echo a|cat|tr a-z A-Z",
    "true", "false", "false\necho $?", 'false\necho "status=$?"',
    "false\n\nexit", "false | true", "true | false", "true | echo OK",
    "exit 12 | echo OK", "echo hi | exit 12", "exit 42", "exit +42", "exit -1",
    "exit 256", "exit 257", "exit 1 2\necho survivor", "exit 9223372036854775807",
    "exit -9223372036854775808", "exit 0\necho unreachable",
    "not_a_minishell_command", "not_a_minishell_command | cat", "true | no_command",
    "/missing/minishell-binary", "/bin/echo direct", "./plain", "./missing", "./",
    "export A=test\necho $A", "export A=1 B=2\necho $A$B", "export A=\nenv | grep ^A=",
    "export A=x\nexport A+=z\necho $A", "export A\nexport A=y\necho $A",
    "export A=x\nunset A\necho $A", "export A=1 | cat\necho $A",
    "unset USER | cat\necho $USER", "export GOOD=ok 2BAD=no\necho $? $GOOD",
    "export V='a b'\nprintf '<%s>\\n' $V", "export V='a b'\nprintf '<%s>\\n' \"$V\"",
    "cd folder\npwd", "cd folder\ncd -\npwd", "cd nowhere\necho $?",
    "cd folder | cat\npwd", "cd\npwd", "unset HOME\ncd", "pwd | cat",
    "echo hi >out\ncat out", "echo hi>out\necho bye>>out\ncat out",
    "echo hi >first >second", "echo first >out\necho second >out",
    "cat <plain >out\ncat out", "cat >out <plain\ncat out", "cat <plain | tr a-z A-Z >out",
    "cat <missing", "cat <missing >out", "cat >out <missing", "cat <missing | echo ok",
    "echo hello >folder", "echo hi >missing/out\necho $?", "echo ignored >out | cat",
    "echo hi | cat <plain", "echo hi | cat >out\necho after", ">out", "echo hello >'two words'",
    "echo before >out\necho after", "echo hi >out|cat", "cat <plain>out",
    "cat <<END\nhello $USER\nEND", "cat <<'END'\nhello $USER\nEND",
    'cat <<"END"\nhello $USER\nEND', "cat <<A <<B\nfirst\nA\nsecond\nB",
    "cat <<EOF | tr a-z A-Z\ntest\nEOF", "cat <<END >out\nvalue\nEND\ncat out",
    "false\ncat <<END\n$?\nEND", "cat <<END\n" + "z" * 140000 + "\nEND",
    "yes hi | head -n 2", "cat large | cat | wc -c", "cat large | head -n 1",
    "echo hi | " + " | ".join(["cat"] * 32),
    "echo ok >out\n" * 80 + "cat out", "echo OK | cat\n" * 60,
    "/bin/echo hi\n" * 60, "unset PATH\n/bin/echo ok", "export PATH=/bin\necho ok | cat",
    "echo hi >", "echo hi |", "| echo hi", "echo > | cat", "echo a > >out",
    "echo 'unclosed", 'echo "unclosed', "echo hi >>>out",
]


def limits():
    resource.setrlimit(resource.RLIMIT_NOFILE, (32, 32))


def run(argv, script, root, env=None):
    for name in ("out", "first", "second", "two words"):
        (root / name).unlink(missing_ok=True)
    if env is None:
        env = dict(ENV, HOME=str(root / "folder"))
    proc = subprocess.Popen(argv, cwd=root, env=env,
                            stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE, start_new_session=True, preexec_fn=limits)
    try:
        out, err = proc.communicate(script.encode(), timeout=12)
    except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        proc.communicate()
        raise AssertionError(f"timeout: {script[:80]}")
    if b"Sanitizer" in err or b"runtime error:" in err or proc.returncode < 0:
        raise AssertionError((script[:80], proc.returncode, err[:900]))
    files = {f.name: f.read_bytes() for f in root.iterdir()
             if f.is_file() and f.name not in ("plain", "large")}
    return proc.returncode, out, bool(err), files


def terminal():
    pid, fd = pty.fork()
    if not pid:
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
        os.execve(SHELL, [SHELL], ENV)

    def prompt(marker=b"user@minishell$ "):
        data = b""
        deadline = time.monotonic() + 4
        while marker not in data:
            if time.monotonic() > deadline:
                raise AssertionError(data[-180:])
            if select.select([fd], [], [], 0.1)[0]:
                data += os.read(fd, 8192)
        return data

    try:
        prompt()
        os.write(fd, b"echo discarded")
        time.sleep(0.15)
        os.write(fd, b"\x03")
        prompt()
        os.write(fd, b"echo $?\n")
        data = prompt()
        assert b"130\r\n" in data and b"discarded\r\n" not in data, data
        for key, code in ((b"\x03", b"130"), (b"\x1c", b"131")):
            # Synchronize with the child, independently of terminal echo.
            os.write(fd, b"sh -c 'echo child-$$; exec cat'\n")
            prompt(b"\r\nchild-")
            os.write(fd, key)
            prompt()
            os.write(fd, b"echo $?\n")
            data = prompt()
            assert code + b"\r\n" in data, data
        os.write(fd, b"\x04")
        deadline = time.monotonic() + 8
        while time.monotonic() < deadline:
            # Drain the PTY while macOS finishes closing the slave.
            if select.select([fd], [], [], 0.05)[0]:
                try:
                    os.read(fd, 8192)
                except OSError as error:
                    if error.errno != errno.EIO:
                        raise
            child, status = os.waitpid(pid, os.WNOHANG)
            if child:
                pid = None
                assert status == 0, status
                return
            time.sleep(0.05)
        raise AssertionError("Ctrl-D failed")
    finally:
        if pid:
            try:
                os.killpg(pid, signal.SIGKILL)
            except (ProcessLookupError, PermissionError):
                os.kill(pid, signal.SIGKILL)
            os.waitpid(pid, 0)
        os.close(fd)


def main():
    failures = []
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory).resolve()
        (root / "plain").write_text("one\ntwo\n")
        (root / "folder").mkdir()
        (root / "large").write_bytes(b"abc\n" * 65536)
        for script in CASES:
            expected = run(["/bin/bash", "--noprofile", "--norc"], script, root)
            actual = run([SHELL], script, root)
            if actual != expected:
                failures.append((script[:70], str(expected)[:115], str(actual)[:115]))
        for arg in ("+", "-", "no", "9223372036854775808", "-9223372036854775809"):
            assert run([SHELL], "exit " + arg, root) == (2, b"", True, {})
        # Bash 3.2 and 5.3 disagree on the status of an extra argument.
        # Keep the original school shell contract and test recovery separately.
        for args in ("1 2", "0 0", "-1 extra", "+42 1 2"):
            script = "exit " + args + "\necho $?\necho survivor"
            assert run([SHELL], script, root) == (0, b"1\nsurvivor\n", True, {})
        recovery = "echo > | cat\necho $?\necho survivor"
        assert run([SHELL], recovery, root) == (0, b"2\nsurvivor\n", True, {})
        for env, level in (({}, b"1"), ({"SHLVL": "5"}, b"6"), ({"SHLVL": "x"}, b"1")):
            assert run([SHELL], "echo $SHLVL", root, env) == (0, level + b"\n", False, {})
    if failures:
        raise AssertionError(failures)
    print(f"{len(CASES)} Bash comparisons and 13 shell-specific checks passed", flush=True)
    terminal()
    print("Interactive Ctrl-C, Ctrl-\\ and Ctrl-D passed")


if __name__ == "__main__":
    main()
