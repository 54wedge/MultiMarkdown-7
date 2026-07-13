#!/usr/bin/env python3
"""
strip_header_comments.py

Remove header comment blocks from C source files and consolidate identical
licenses into a third_party_licenses directory.

Usage:
    # Dry run (preview only, no files changed):
    python3 strip_header_comments.py --dry-run

    # Actually apply changes:
    python3 strip_header_comments.py

What it does:
1. Scans .c, .h, .re files in src/ (recursively)
2. Strips leading /* */ block comments (only whitespace between them)
3. Does NOT touch #include, #ifndef, #define, #pragma, or // comments
4. For files where the license is embedded after code/guards (not strippable),
   the license is still recorded but marked as NOT STRIPPED
5. Groups identical licenses and writes them to third_party_licenses/
6. Writes LICENSE_MAP.txt with all files, including those not stripped
7. Cleans up stale license files from previous runs
8. Only writes files when content actually changes (git-friendly)

Determinism:
- License filenames use SHA256 hashes of normalized text → deterministic
- File lists are sorted → deterministic ordering
- No timestamps or non-deterministic data in output
"""

import os
import re
import sys
import hashlib
from pathlib import Path
from collections import defaultdict

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

SRC_DIR = Path(__file__).parent / "src"
LICENSE_DIR = Path(__file__).parent / "third_party_licenses"
MAP_FILE = LICENSE_DIR / "LICENSE_MAP.txt"

# File extensions to process
EXTENSIONS = {".c", ".h", ".re"}

# Keywords that indicate a comment block is a license (not just doxygen docs)
LICENSE_KEYWORDS = [
	"copyright",
	"license",
	"permission is hereby granted",
	"all rights reserved",
	"public domain",
	"redistribution and use",
	"mit license",
	"bsd",
	"the software is provided",
	"disclaimer",
]


# ---------------------------------------------------------------------------
# Parser: extract leading block comments only
# ---------------------------------------------------------------------------

def find_block_comment_end(content: str, start: int) -> int:
	"""
	Find the end of a C block comment starting at `start`.
	`content[start:start+2]` must be `/*`.
	Returns the index just after the closing `*/`, or -1 if unterminated.
	"""
	close = content.find('*/', start + 2)
	if close == -1:
		return -1
	return close + 2


def extract_leading_block_comments(content: str) -> tuple[str, list[str]]:
	"""
	Extract consecutive C block comments (/* ... */ or /** ... */) from the
	very beginning of a file. Only blank lines (whitespace + newline) are
	allowed between comment blocks and before the first comment.

	Preprocessor directives (#include, #define, etc.), line comments (//),
	and any other non-whitespace content will stop extraction.

	Returns:
		(remaining_content, comment_blocks)
		where comment_blocks is a list of raw comment texts (including /* */).
	"""
	i = 0
	n = len(content)
	comment_blocks = []

	# Allow leading blank lines before the first comment
	while i < n:
		j = i
		while j < n and content[j] in ' \t':
			j += 1
		if j < n and content[j] == '\n':
			i = j + 1
			continue
		if j < n and content[j] == '\r':
			i = j + (2 if j + 1 < n and content[j+1] == '\n' else 1)
			continue
		break

	# Now consume consecutive block comments separated by blank lines
	while i < n:
		j = i
		while j < n and content[j] in ' \t':
			j += 1

		if j >= n:
			break

		# Must be a block comment
		if content[j:j+2] != '/*':
			break

		end = find_block_comment_end(content, j)
		if end == -1:
			break

		comment_text = content[i:end]
		comment_blocks.append(comment_text)
		i = end

		# After a block comment, allow blank lines before the next comment
		while i < n:
			j = i
			while j < n and content[j] in ' \t':
				j += 1
			if j < n and content[j] == '\n':
				i = j + 1
				continue
			if j < n and content[j] == '\r':
				i = j + (2 if j + 1 < n and content[j+1] == '\n' else 1)
				continue
			break

	# If we didn't find any block comments, return content unchanged
	if not comment_blocks:
		return content, []

	# Eat one trailing newline after the last comment block (if present)
	# so the code doesn't start with a blank line
	j = i
	while j < n and content[j] in ' \t':
		j += 1
	if j < n and content[j] == '\n':
		i = j + 1
	elif j < n and content[j] == '\r':
		i = j + (2 if j + 1 < n and content[j+1] == '\n' else 1)

	remaining = content[i:]
	return remaining, comment_blocks


def find_all_block_comments(content: str) -> list[str]:
	"""
	Find ALL C block comments anywhere in the file content.
	Returns a list of raw comment texts (including /* */).
	"""
	comments = []
	i = 0
	n = len(content)
	while i < n:
		# Find next /*
		start = content.find('/*', i)
		if start == -1:
			break
		end = find_block_comment_end(content, start)
		if end == -1:
			break
		comments.append(content[start:end])
		i = end
	return comments


# ---------------------------------------------------------------------------
# License identification
# ---------------------------------------------------------------------------

def is_license_block(text: str) -> bool:
	"""Check if a comment block contains license/copyright text."""
	lower = text.lower()
	return any(kw in lower for kw in LICENSE_KEYWORDS)


def is_strong_license_block(text: str) -> bool:
	"""
	Stronger check for embedded license detection.
	Requires at least 2 license keywords to match, or a single match
	of a high-confidence phrase, to avoid false positives from
	comments that merely mention "BSD" or link to a license URL.
	"""
	lower = text.lower()

	# High-confidence single-keyword phrases (unlikely to appear in
	# non-license comments)
	strong_singles = [
		"permission is hereby granted",
		"redistribution and use in source and binary forms",
		"the above copyright notice and this permission notice",
		"without warranty of any kind",
	]
	if any(kw in lower for kw in strong_singles):
		return True

	# Otherwise require at least 2 weaker keywords
	weak_keywords = [
		"copyright",
		"license",
		"all rights reserved",
		"public domain",
		"mit license",
		"bsd",
		"the software is provided",
		"disclaimer",
	]
	match_count = sum(1 for kw in weak_keywords if kw in lower)
	return match_count >= 2


def normalize_license(text: str) -> str:
	"""
	Normalize license text for comparison.
	- Strip comment markers (/*, */, leading * on each line)
	- Collapse whitespace
	- Strip leading/trailing blank lines
	"""
	text = text.strip()
	if text.startswith('/*'):
		text = text[2:]
	if text.endswith('*/'):
		text = text[:-2]
	# For /******** ... ********/ style
	text = text.strip('*')
	text = text.strip()

	lines = text.split('\n')
	cleaned_lines = []

	for line in lines:
		stripped = line.strip()
		# Remove leading '*' commonly used in block comments
		if stripped.startswith('*'):
			stripped = stripped[1:]
		stripped = stripped.strip()
		cleaned_lines.append(stripped)

	text = '\n'.join(cleaned_lines)
	text = text.strip()

	# Collapse sequences of 3+ newlines into 2
	text = re.sub(r'\n{3,}', '\n\n', text)

	return text


def license_hash(text: str) -> str:
	"""Generate a hash for a normalized license text."""
	return hashlib.sha256(text.encode('utf-8')).hexdigest()[:12]


def extract_license_name(text: str) -> str:
	"""
	Try to extract a meaningful name from the license text.
	Returns something like 'MIT_Fletcher_Penney_2024-2026' or 'BSD_uthash'.
	"""
	normalized = normalize_license(text)
	lower = normalized.lower()

	# Try to find copyright holder
	copyright_match = re.search(
		r'copyright\s+(?:\(c\)|©)?\s*([0-9]{4}[-–—0-9,\s]*)\s+([^\n.]+)',
		lower
	)
	if copyright_match:
		years = copyright_match.group(1).strip()
		holder = copyright_match.group(2).strip()
		holder = re.sub(r'\s+', '_', holder).strip('_')
		holder = holder[:40]
		return f"{holder}_{years}"

	# Check for public domain
	if "public domain" in lower:
		return "PublicDomain"

	if "mit license" in lower:
		return "MIT"
	if "bsd" in lower:
		return "BSD"
	if "apache" in lower:
		return "Apache"
	if "isc" in lower or "permission to use" in lower:
		return "ISC"

	return "Unknown"


def license_short_id(text: str) -> str:
	"""Generate a short, stable identifier for a license."""
	normalized = normalize_license(text)
	return license_hash(normalized)


# ---------------------------------------------------------------------------
# Main processing
# ---------------------------------------------------------------------------

def collect_files(src_dir: Path) -> list[Path]:
	"""Collect all source files to process."""
	files = []
	for ext in EXTENSIONS:
		files.extend(sorted(src_dir.rglob(f"*{ext}")))
	return files


def process_file(filepath: Path) -> tuple[str | None, str | None]:
	"""
	Process a single file to strip leading license comments.

	Returns:
		(new_content, combined_license_text) if license blocks were found,
		(new_content, None) if non-license comments were stripped but no license,
		(None, None) if no header comments found.
	"""
	with open(filepath, 'r', encoding='utf-8') as f:
		content = f.read()

	remaining, comment_blocks = extract_leading_block_comments(content)

	if not comment_blocks:
		return None, None

	# Separate license blocks from documentation blocks
	license_blocks = [b for b in comment_blocks if is_license_block(b)]

	if license_blocks:
		combined_license = '\n'.join(normalize_license(b) for b in license_blocks)
		return remaining, combined_license
	else:
		# Non-license blocks only -- still strip, but no license to report
		return remaining, None


def find_embedded_licenses(filepath: Path) -> list[str]:
	"""
	Find license blocks in the HEADER REGION of a file (first 1500 chars)
	for files whose license is embedded after code/preprocessor guards
	and couldn't be stripped by extract_leading_block_comments.

	Requires stronger evidence: the comment must contain at least 2
	license-related keywords to avoid false positives.
	Returns a list of normalized license texts.
	"""
	with open(filepath, 'r', encoding='utf-8') as f:
		content = f.read()

	# Only scan the header region (first 1500 characters)
	header_region = content[:1500]

	all_comments = find_all_block_comments(header_region)
	license_comments = []
	for c in all_comments:
		if is_strong_license_block(c):
			license_comments.append(c)
	return [normalize_license(c) for c in license_comments]


def write_file_if_changed(filepath: Path, new_content: str, dry_run: bool):
	"""Write new content back to the file."""
	if dry_run:
		print(f"  [DRY RUN] Would strip header from: {filepath}")
		return
	with open(filepath, 'w', encoding='utf-8') as f:
		f.write(new_content)
	print(f"  Stripped: {filepath}")


def _write_if_changed(filepath: Path, new_content: str) -> bool:
	"""
	Write content to file only if it differs from what's already there.
	Returns True if the file was written (changed), False if unchanged.
	"""
	try:
		with open(filepath, 'r', encoding='utf-8') as f:
			existing = f.read()
		if existing == new_content:
			return False
	except FileNotFoundError:
		pass
	with open(filepath, 'w', encoding='utf-8') as f:
		f.write(new_content)
	return True


def _cleanup_stale_files(directory: Path, expected_files: set):
	"""
	Remove files in `directory` that are not in `expected_files`.
	This cleans up license files that are no longer referenced by any source.
	"""
	if not directory.exists():
		return
	for item in sorted(directory.iterdir()):
		if item.is_file() and item.name not in expected_files:
			item.unlink()
			print(f"  Removed stale: {item.name}")


def main():
	dry_run = "--dry-run" in sys.argv

	print("=" * 60)
	print("Strip Header Comments & Consolidate Licenses")
	print("=" * 60)
	if dry_run:
		print("*** DRY RUN MODE -- no files will be modified ***")
	print()

	files = collect_files(SRC_DIR)
	print(f"Found {len(files)} source files to process.\n")

	# ---- Pass 1: strip leading comment blocks ----
	stripped_license_groups = defaultdict(list)  # hash -> [(relpath, license_text)]
	files_to_update = []

	for filepath in files:
		rel = filepath.relative_to(SRC_DIR)
		result = process_file(filepath)
		if result[0] is None:
			continue
		new_content, license_text = result
		if license_text:
			lid = license_short_id(license_text)
			stripped_license_groups[lid].append((rel, license_text))
		files_to_update.append((filepath, new_content))

	# ---- Pass 2: find embedded licenses in files not stripped ----
	stripped_files = {str(rel) for entries in stripped_license_groups.values() for rel, _ in entries}
	# Also include files that had non-license blocks stripped
	for fp, _ in files_to_update:
		rel = str(fp.relative_to(SRC_DIR))
		stripped_files.add(rel)

	embedded_license_groups = defaultdict(list)  # hash -> [(relpath, license_text, status)]
	no_license_files = []  # [(relpath, note)]

	for filepath in files:
		rel = str(filepath.relative_to(SRC_DIR))
		if rel in stripped_files:
			continue  # already handled

		embedded = find_embedded_licenses(filepath)
		if embedded:
			combined = '\n'.join(embedded)
			lid = license_short_id(combined)
			embedded_license_groups[lid].append((Path(rel), combined, "NOT STRIPPED (embedded after code/guards)"))
		else:
			# Check if there's at least a descriptive comment at the top
			with open(filepath, 'r', encoding='utf-8') as f:
				content = f.read()
			header_region = content[:1500]
			all_comments = find_all_block_comments(header_region)
			# Also check for // comments in first few lines
			first_lines = content[:500].split('\n')
			line_comments = [l.strip() for l in first_lines if l.strip().startswith('//')]

			if all_comments or line_comments:
				note_parts = []
				for c in all_comments[:2]:
					# Truncate long comments for the note
					short = c.strip()[:120].replace('\n', ' ')
					note_parts.append(short)
				for lc in line_comments[:2]:
					note_parts.append(lc[:120])
				note = " | ".join(note_parts) if note_parts else "no recognizable license"
			else:
				note = "no recognizable license block"
			no_license_files.append((Path(rel), note))

	# ---- Print summary ----
	# If nothing to strip and license dir already exists, we're up to date.
	# Skip noise and just report any new files vs existing LICENSE_MAP.
	if not files_to_update and LICENSE_DIR.exists():
		print("All source files already processed.")
		new_embedded = 0
		for lid, entries in sorted(embedded_license_groups.items()):
			name = extract_license_name(entries[0][1])
			filename_lic = f"{lid}_{name}.txt"
			if not (LICENSE_DIR / filename_lic).exists():
				print(f"  New embedded license: {filename_lic}")
				new_embedded += 1
		mapped_existing = set()
		if MAP_FILE.exists():
			with open(MAP_FILE, 'r', encoding='utf-8') as f:
				for line in f:
					s = line.strip()
					if s.startswith('src/'):
						p = s.split()[0]
						if p.startswith('src/'):
							p = p[4:]
						mapped_existing.add(p)
		new_no_license = [(rel, note) for rel, note in no_license_files if str(rel) not in mapped_existing]
		if new_no_license:
			print(f"  New files without detectable license: {len(new_no_license)}")
			for rel, note in sorted(new_no_license, key=lambda x: str(x[0])):
				print(f"    - src/{rel}: {note[:80]}")
		if not new_embedded and not new_no_license:
			print("  LICENSE_MAP.txt is up to date.")
		return

	if stripped_license_groups:
		print("License groups found (stripped from file headers):")
		for lid, entries in sorted(stripped_license_groups.items()):
			name = extract_license_name(entries[0][1])
			print(f"\n  [{lid}] {name} ({len(entries)} files):")
			for rel, _ in entries[:5]:
				print(f"    - src/{rel}")
			if len(entries) > 5:
				print(f"    ... and {len(entries) - 5} more")
		print()

	if embedded_license_groups:
		print("License groups found (NOT STRIPPED - embedded in code):")
		for lid, entries in sorted(embedded_license_groups.items()):
			name = extract_license_name(entries[0][1])
			print(f"\n  [{lid}] {name} ({len(entries)} files):")
			for rel, _, status in entries:
				print(f"    - src/{rel}  [{status}]")
		print()

	if not files_to_update and not embedded_license_groups and not no_license_files:
		print("No files with header comments found. Nothing to do.")
		return

	# If no files need stripping and license directory already exists,
	# we're up to date -- don't regenerate anything
	if not files_to_update and LICENSE_DIR.exists():
		print("All source files already processed.")
		# Check if any new embedded licenses appeared
		new_embedded = 0
		for lid, entries in sorted(embedded_license_groups.items()):
			name = extract_license_name(entries[0][1])
			filename = f"{lid}_{name}.txt"
			filepath = LICENSE_DIR / filename
			if not filepath.exists():
				print(f"  New embedded license: {filename}")
				new_embedded += 1
		mapped_existing = set()
		if MAP_FILE.exists():
			with open(MAP_FILE, 'r', encoding='utf-8') as f:
				for line in f:
					s = line.strip()
					if s.startswith('src/'):
						p = s.split()[0]
						if p.startswith('src/'):
							p = p[4:]
						mapped_existing.add(p)
		new_no_license = [(rel, note) for rel, note in no_license_files if str(rel) not in mapped_existing]
		if new_no_license:
			print(f"  New files without detectable license: {len(new_no_license)}")
			for rel, note in sorted(new_no_license, key=lambda x: str(x[0])):
				print(f"    - src/{rel}: {note[:80]}")
		if not new_embedded and not new_no_license:
			print("  LICENSE_MAP.txt is up to date.")
		return

	print(f"Files to strip: {len(files_to_update)}")
	print(f"Files with embedded licenses (not stripped): {sum(len(v) for v in embedded_license_groups.values())}")
	if no_license_files:
		print(f"Files with no detectable license block: {len(no_license_files)}")
		for rel, note in sorted(no_license_files, key=lambda x: str(x[0])):
			print(f"    - src/{rel}: {note[:100]}")
	print()

	# ---- Apply: strip headers ----
	print("Stripping headers...")
	for filepath, new_content in files_to_update:
		write_file_if_changed(filepath, new_content, dry_run)

	# ---- Write license files ----
	if not dry_run:
		LICENSE_DIR.mkdir(parents=True, exist_ok=True)
		print(f"\nWriting licenses to {LICENSE_DIR}/ ...")

		lid_to_filename = {}
		expected_files = {"LICENSE_MAP.txt"}

		# Merge stripped and embedded groups for writing
		all_entries_by_lid = defaultdict(list)

		for lid, entries in stripped_license_groups.items():
			for rel, lic_text in entries:
				all_entries_by_lid[lid].append((rel, lic_text, "STRIPPED"))

		for lid, entries in embedded_license_groups.items():
			for rel, lic_text, status in entries:
				all_entries_by_lid[lid].append((rel, lic_text, status))

		for lid, entries in sorted(all_entries_by_lid.items()):
			name = extract_license_name(entries[0][1])
			filename = f"{lid}_{name}.txt"
			lid_to_filename[lid] = filename
			expected_files.add(filename)

			license_text = entries[0][1]

			filepath = LICENSE_DIR / filename
			header_lines = [
				f"License: {name}",
				f"ID: {lid}",
				f"Applies to {len(entries)} file(s):",
			]
			for rel, _, status in sorted(entries, key=lambda x: str(x[0])):
				if status == "STRIPPED":
					header_lines.append(f"  src/{rel}")
				else:
					header_lines.append(f"  src/{rel}  [{status}]")

			full_content = (
				'\n'.join(header_lines) +
				'\n\n' + '=' * 60 + '\n\n' +
				license_text + '\n'
			)

			written = _write_if_changed(filepath, full_content)
			if written:
				print(f"  Wrote: {filename}")
			else:
				print(f"  Unchanged: {filename}")

		# Build LICENSE_MAP.txt content
		map_lines = [
			"License Map for src/",
			"=" * 60,
			"",
			"Each source file's original header license has been extracted.",
			"See individual license files in this directory for full text.",
			"",
			"Files marked [NOT STRIPPED] have their license embedded after",
			"code or preprocessor guards and could not be automatically removed.",
			"",
		]

		for lid, entries in sorted(all_entries_by_lid.items()):
			filename = lid_to_filename[lid]
			map_lines.append(f"\n[{filename}]")
			for rel, _, status in sorted(entries, key=lambda x: str(x[0])):
				if status == "STRIPPED":
					map_lines.append(f"  src/{rel}")
				else:
					map_lines.append(f"  src/{rel}  [{status}]")

		if no_license_files:
			map_lines.append(f"\n[NO DETECTABLE LICENSE BLOCK]")
			for rel, note in sorted(no_license_files, key=lambda x: str(x[0])):
				map_lines.append(f"  src/{rel}  [{note}]")

		map_content = '\n'.join(map_lines) + '\n'
		written = _write_if_changed(MAP_FILE, map_content)
		if written:
			print(f"  Wrote: LICENSE_MAP.txt")
		else:
			print(f"  Unchanged: LICENSE_MAP.txt")

		# Clean up stale license files from previous runs.
		# Only clean up if we actually generated new license data
		# (i.e., there were files to strip or new embedded licenses found).
		# If nothing changed, leave existing files alone.
		if files_to_update or embedded_license_groups:
			_cleanup_stale_files(LICENSE_DIR, expected_files)

	print()
	print("Done!")

	if dry_run:
		print("\nRun without --dry-run to apply changes.")


if __name__ == "__main__":
	main()
