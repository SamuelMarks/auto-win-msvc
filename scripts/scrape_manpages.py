"""Scrape POSIX/Linux man7.org HTML pages into JSON API contract specifications."""

from __future__ import annotations

import json
import os
import re
import sys
import urllib.request
from html import unescape


def strip_html(html: str) -> str:
    """Strip HTML tags and collapse horizontal whitespace."""
    text = re.sub(r"<[^>]+>", "", html)
    text = re.sub(r"[ \t]+", " ", text)
    return text.strip()


def scrape_function(func_name: str, header_name: str) -> dict[str, str] | None:
    """Fetch and extract the prototype and summary description for func_name."""
    _ = header_name
    urls_to_try = [
        f"https://man7.org/linux/man-pages/man3/{func_name}.3p.html",
        f"https://man7.org/linux/man-pages/man2/{func_name}.2.html",
        f"https://man7.org/linux/man-pages/man3/{func_name}.3.html",
    ]

    html: str | None = None
    for url in urls_to_try:
        try:
            with urllib.request.urlopen(url) as resp:
                raw: bytes = resp.read()
            html = raw.decode("utf-8")
            break
        except OSError:
            continue

    if not html:
        print(f"Failed to fetch {func_name} from any known man page URLs.")
        return None

    synopsis = ""
    description = ""

    synopsis_match = re.search(
        r'<a id="SYNOPSIS".*?</h2>\s*<pre>(.*?)</pre>', html, re.DOTALL
    )
    if synopsis_match:
        raw_syn = unescape(synopsis_match.group(1))
        lines = raw_syn.split("\n")
        proto_lines: list[str] = []
        in_func = False
        for line in lines:
            if func_name + "(" in strip_html(line):
                proto_lines.append(line)
                in_func = True
                if ";" in line:
                    break
            elif in_func:
                proto_lines.append(line)
                if ";" in line:
                    break
        synopsis = " ".join(strip_html(ln) for ln in proto_lines)

    desc_match = re.search(
        r'<a id="DESCRIPTION".*?</h2>\s*<pre>(.*?)</pre>', html, re.DOTALL
    )
    if desc_match:
        raw_desc = unescape(desc_match.group(1))
        paragraphs = raw_desc.split("\n\n")
        description = strip_html(paragraphs[0]).replace("\n", " ")

    if synopsis and description:
        return {"prototype": synopsis, "description": description}
    return None


def main() -> None:
    """CLI entry point scraping prototypes for a header and list of functions."""
    if len(sys.argv) < 3:
        print("Usage: python scrape_manpages.py <header.h> <func1> <func2> ...")
        sys.exit(1)

    header = sys.argv[1]
    funcs = sys.argv[2:]

    os.makedirs("specs", exist_ok=True)
    out_file = os.path.join("specs", header.replace("/", "_").replace(".h", ".json"))

    data: dict[str, dict[str, dict[str, str]]] = {}
    if os.path.exists(out_file):
        with open(out_file, "r", encoding="utf-8") as handle:
            loaded = json.load(handle)
            if isinstance(loaded, dict):
                data = loaded

    if header not in data:
        data[header] = {}

    for func in funcs:
        print(f"Scraping {func}...")
        res = scrape_function(func, header)
        if res:
            data[header][func] = res
        else:
            data[header][func] = {
                "prototype": f"int {func}(void);",
                "description": f"Documentation for {func} not available.",
            }

    with open(out_file, "w", encoding="utf-8") as handle:
        json.dump(data, handle, indent=4)

    print(f"Saved to {out_file}")


if __name__ == "__main__":
    main()
