#!/usr/bin/env python3
"""
Dong bo toan bo 8 tai lieu .md goc + bo ma nguon C11 (code/) vao index.html.
Chay: python scripts/sync_html.py
"""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INDEX_HTML = ROOT / "index.html"

MD_DOCS = [
    ("lab_search_algorithms", "lab_search_algorithms.md", "Tìm Kiếm (Search)"),
    ("lab_selection_insert_bubble", "lab_selection_insert_bubble.md", "Sắp Xếp (Sorting)"),
    ("lab_quicksort", "lab_quicksort.md", "Sắp Xếp (Sorting)"),
    ("lab_mergesort_heapsort", "lab_mergesort_heapsort.md", "Sắp Xếp (Sorting)"),
    ("lab_countingsort", "lab_countingsort.md", "Sắp Xếp (Sorting)"),
    ("linked_list", "linked_list.md", "Cấu Trúc Dữ Liệu (Data Structures)"),
    ("stack_queue", "stack_queue.md", "Cấu Trúc Dữ Liệu (Data Structures)"),
    ("tree_bst", "tree_bst.md", "Cấu Trúc Dữ Liệu (Data Structures)"),
]

CODE_MODULES = [
    {
        "id": "code_readme",
        "filename": "code/README.md",
        "downloadName": "README.md",
        "title": "Hướng Dẫn Bộ Mã Nguồn C11 (A–Z)",
        "files": [("code/README.md", "md")],
        "raw_markdown": True,
    },
    {
        "id": "code_utils",
        "filename": "code/src/utils.h & .c",
        "downloadName": "utils.c",
        "title": "Code C11 — Tiện Ích Chung (utils)",
        "files": [("code/src/utils.h", "c"), ("code/src/utils.c", "c")],
    },
    {
        "id": "code_sorting_basic",
        "filename": "code/src/sorting_basic.h & .c",
        "downloadName": "sorting_basic.c",
        "title": "Code C11 — Lab 1: Selection, Bubble, Insertion Sort",
        "files": [("code/src/sorting_basic.h", "c"), ("code/src/sorting_basic.c", "c")],
    },
    {
        "id": "code_sorting_advanced",
        "filename": "code/src/sorting_advanced.h & .c",
        "downloadName": "sorting_advanced.c",
        "title": "Code C11 — Lab 2–4: Quick, Merge, Heap, Counting Sort",
        "files": [("code/src/sorting_advanced.h", "c"), ("code/src/sorting_advanced.c", "c")],
    },
    {
        "id": "code_searching",
        "filename": "code/src/searching.h & .c",
        "downloadName": "searching.c",
        "title": "Code C11 — Lab 5: Thuật Toán Tìm Kiếm & SinhVien*",
        "files": [("code/src/searching.h", "c"), ("code/src/searching.c", "c")],
    },
    {
        "id": "code_linked_list",
        "filename": "code/src/linked_list.h & .c",
        "downloadName": "linked_list.c",
        "title": "Code C11 — Lab 6: Danh Sách Liên Kết Đơn",
        "files": [("code/src/linked_list.h", "c"), ("code/src/linked_list.c", "c")],
    },
    {
        "id": "code_stack_queue",
        "filename": "code/src/stack_queue.h & .c",
        "downloadName": "stack_queue.c",
        "title": "Code C11 — Lab 7: Stack (LIFO) & Circular Queue (FIFO)",
        "files": [("code/src/stack_queue.h", "c"), ("code/src/stack_queue.c", "c")],
    },
    {
        "id": "code_bst",
        "filename": "code/src/bst.h & .c",
        "downloadName": "bst.c",
        "title": "Code C11 — Lab 8: Cây Nhị Phân Tìm Kiếm (BST)",
        "files": [("code/src/bst.h", "c"), ("code/src/bst.c", "c")],
    },
    {
        "id": "code_main",
        "filename": "code/src/main.c",
        "downloadName": "main.c",
        "title": "Code C11 — Chương Trình Chính (Menu Tương Tác A–Z)",
        "files": [("code/src/main.c", "c")],
    },
    {
        "id": "code_tests",
        "filename": "code/tests/test_all.c",
        "downloadName": "test_all.c",
        "title": "Code C11 — Bộ Kiểm Thử Tự Động (Unit Tests)",
        "files": [("code/tests/test_all.c", "c")],
    },
    {
        "id": "code_build_scripts",
        "filename": "code/Makefile & build.ps1",
        "downloadName": "Makefile",
        "title": "Script Biên Dịch & Chạy Test (Makefile & PowerShell)",
        "files": [("code/Makefile", "makefile"), ("code/build.ps1", "powershell")],
    },
]


def read_text(rel_path: str) -> str:
    return (ROOT / rel_path).read_text(encoding="utf-8").replace("\r\n", "\n")


def build_docs_data() -> list[dict]:
    docs = []

    # 1. Giu nguyen van 100% 8 file .md goc
    for doc_id, filename, category in MD_DOCS:
        docs.append({
            "id": doc_id,
            "filename": filename,
            "category": category,
            "kind": "doc",
            "content": read_text(filename),
        })

    # 2. Nhung tron bo ma nguon C11 (A-Z)
    for mod in CODE_MODULES:
        if mod.get("raw_markdown"):
            rel_path, _ = mod["files"][0]
            content = read_text(rel_path)
            raw_source = content
        else:
            parts = [f"# {mod['title']}\n"]
            raw_parts = []
            for rel_path, lang in mod["files"]:
                src = read_text(rel_path)
                parts.append(f"## Tệp `{rel_path}`\n\n```{lang}\n{src.rstrip()}\n```\n")
                raw_parts.append(src)
            content = "\n".join(parts)
            # Neu la cap .h/.c thi tai file .c (phan tu cuoi); neu 1 file thi tai file do
            raw_source = raw_parts[-1]

        docs.append({
            "id": mod["id"],
            "filename": mod["filename"],
            "downloadName": mod["downloadName"],
            "category": "Mã Nguồn C11 (A–Z)",
            "kind": "code",
            "content": content,
            "rawSource": raw_source,
        })

    return docs


def safe_json_for_script(obj) -> str:
    s = json.dumps(obj, ensure_ascii=False)
    # Escape ky tu tranh pha vo the <script>
    s = s.replace("<", "\\u003c").replace(">", "\\u003e").replace("&", "\\u0026")
    return s


def main() -> None:
    html = INDEX_HTML.read_text(encoding="utf-8")
    docs_data = build_docs_data()
    new_line = f"    const DOCS_DATA = {safe_json_for_script(docs_data)};"

    pattern = re.compile(r"^\s*const DOCS_DATA = \[.*\];\s*$", re.MULTILINE)
    if not pattern.search(html):
        raise RuntimeError("Khong tim thay dong 'const DOCS_DATA = [...];' trong index.html")

    updated = pattern.sub(lambda _: new_line, html, count=1)
    INDEX_HTML.write_text(updated, encoding="utf-8")
    print(f"Da dong bo thanh cong {len(docs_data)} muc vao {INDEX_HTML.name} ({len(updated):,} ky tu).")


if __name__ == "__main__":
    main()
