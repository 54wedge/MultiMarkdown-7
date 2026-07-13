#!/usr/bin/env python3
"""MultiMarkdown 7 test runner.

  python3 run_tests.py         # both regression + obsidian
  python3 run_tests.py --reg   # regression only (must pass)
  python3 run_tests.py --obs   # obsidian only (development)
"""

import subprocess
import sys
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
MMD = ROOT / "multimarkdown"
SCRIPT = ROOT / "tests" / "MMDTest.sh"

REGRESSION = [
    ("mmd-7",               "parse -r",              "MMD7Tests",    "text", "html"),
    ("mmd-7-compatible",    "parse -c",              "MMD7Tests",    "text", "htmlc"),
    ("mmd-7-critic-accept", "parse -A",              "CriticMarkup", "text", "htmla"),
    ("mmd-7-critic-reject", "parse -R",              "CriticMarkup", "text", "htmlr"),
    ("mmd-7-latex",         "parse -r -t latex",     "MMD7Tests",    "text", "tex"),
    ("mmd-7-opml",          "parse -r -t opml",      "MMD7Tests",    "text", "opml"),
    ("mmd-7-beamer",        "parse -r -t beamer",    "Beamer",       "text", "tex2"),
    ("mmd-7-ast",           "parse -r -t ast",       "MMD7Tests",    "text", "ast"),
    ("mmd-7-opml2html",     "parse -O -t html",      "Import",       "opml", "html"),
    ("mmd-7-opml2mmd",      "parse -O -t mmd",       "Import",       "opml", "mmd"),
    ("mmd-7-itmz2html",     "parse -I -t html",      "Import",       "itmz", "html"),
    ("mmd-7-itmz2mmd",      "parse -I -t mmd",       "Import",       "itmz", "mmd"),
    ("mmd-7-html2html",     "parse -H -t html",      "Import",       "html", "html2"),
]

OBSIDIAN = [
    ("Obsidian",            "parse",                 "Obsidian",     "text", "html"),
]


# ── helpers ───────────────────────────────────────────────────────

def split_html_sections(html):
    """Split HTML body into (section_name, content) pairs via <h1 id=\"...\">."""
    sections = []
    pos = 0
    last_id = None

    while pos < len(html):
        m = re.search(r'<h1 id="([^"]+)">', html[pos:])
        if not m:
            if last_id is not None:
                body_end = html.find("</body>", pos)
                if body_end != -1:
                    sections[-1] = (sections[-1][0], html[pos:body_end])
            break

        tag_start = pos + m.start()
        h1_close = html.find(">", pos + m.start())
        h1_end = html.find("</h1>", h1_close)
        if h1_close == -1 or h1_end == -1:
            break

        sec_name = html[h1_close + 1 : h1_end]

        if last_id is not None:
            sections[-1] = (sections[-1][0], html[pos:tag_start])

        pos = h1_end + 5
        while pos < len(html) and html[pos] == "\n":
            pos += 1

        sections.append((sec_name, ""))
        last_id = m.group(1)

    return sections


def run_regression(name, args, folder, ext_in, ext_out):
    """Run via MMDTest.sh (full file comparison)."""
    test_dir = str(ROOT / "tests" / folder)
    if not os.path.isdir(test_dir):
        print(f"  {name:25s} SKIP")
        return None

    cmd = ["bash", str(SCRIPT), str(MMD), args, test_dir, ext_in, ext_out]
    r = subprocess.run(cmd, capture_output=True, text=True)
    print(f"  {name:25s} ", end="")
    if r.returncode == 0:
        for line in r.stdout.strip().split("\n"):
            if "passed" in line and "failed" in line:
                print(line.strip())
                break
        else:
            print("OK")
        return True
    else:
        lines = r.stdout.strip().split("\n")
        summary = ""
        for line in lines:
            if "passed" in line and "failed" in line:
                summary = line.strip()
            elif "failed" in line:
                print(f"FAIL ({line.strip()})")
        if summary:
            print(f"  {'':25s} {summary}")
        return False


def run_obsidian(name, args, folder, ext_in, ext_out):
    """Run with per-section granularity."""
    test_dir = ROOT / "tests" / folder
    if not test_dir.is_dir():
        print(f"  {name:25s} SKIP")
        return None, []

    passed = 0
    failed = 0
    failures = []

    for f in sorted(test_dir.iterdir()):
        if not f.suffix == "." + ext_in:
            continue
        base = f.stem
        ref = test_dir / (base + "." + ext_out)
        if not ref.is_file():
            continue

        r = subprocess.run(
            [str(MMD)] + args.split() + [str(f)],
            capture_output=True, text=True,
        )
        actual_html = r.stdout
        expected_html = ref.read_text()

        act_sec = split_html_sections(actual_html)
        exp_map = {n: c for n, c in split_html_sections(expected_html)}

        for sec_name, sec_content in act_sec:
            label = f"{base}/{sec_name}"
            if sec_name in exp_map:
                if sec_content.strip() == exp_map[sec_name].strip():
                    passed += 1
                else:
                    failed += 1
                    failures.append((label, sec_content.strip(), exp_map[sec_name].strip()))
            else:
                failed += 1
                failures.append((label, sec_content.strip(), None))

    return (passed, failed), failures


# ── main ──────────────────────────────────────────────────────────

def main():
    if not MMD.exists():
        print(f"ERROR: {MMD} not found. Run: xmake release")
        sys.exit(1)

    run_reg = "--reg" in sys.argv
    run_obs = "--obs" in sys.argv
    if not run_reg and not run_obs:
        run_reg = run_obs = True

    print(f"MultiMarkdown 7 Test Suite\n{'=' * 50}")

    if run_reg:
        print("\n[regression]")
        for args in REGRESSION:
            run_regression(*args)

    if run_obs:
        total_p = total_f = 0
        all_failures = []
        for args in OBSIDIAN:
            (p, f), failures = run_obsidian(*args)
            total_p += p
            total_f += f
            all_failures.extend(failures)

        print(f"{total_p} passed, {total_f} failed")
        for label, actual, expected in all_failures:
            print(f"*** {label} ***")
            print("---")
            if expected is not None:
                print(expected)
                print("===")
            print(actual)
            print("---")

    print(f"\n{'=' * 50}")
    sys.exit(0)


if __name__ == "__main__":
    main()
