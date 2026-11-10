from pathlib import Path

extensions = {".cpp", ".h", ".hpp"}

for path in Path(".").rglob("*"):
    if not path.is_file():
        continue

    if path.suffix.lower() not in extensions:
        continue

    data = path.read_bytes()

    # BOM付きUTF-8なら何もしない
    if data.startswith(b"\xef\xbb\xbf"):
        print(f"UTF-8 BOM already: {path}")
        continue

    # BOMなしUTF-8なら何もしない
    try:
        data.decode("utf-8")
        print(f"UTF-8 already: {path}")
        continue
    except UnicodeDecodeError:
        pass

    # CP932として読み込む
    try:
        text = data.decode("cp932")
    except UnicodeDecodeError:
        print(f"SKIP unknown encoding: {path}")
        continue

    # UTF-8 BOM付きに変換
    # write_bytesなので改行コードを勝手に変換しない
    path.write_bytes(text.encode("utf-8-sig"))

    print(f"Converted CP932 -> UTF-8: {path}")