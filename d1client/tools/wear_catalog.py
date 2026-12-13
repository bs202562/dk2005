"""Build the 3D wardrobe catalogue from the local client's original resources.

Run python tools/wear_catalog.py from d1client (no third-party packages).
Use --check to verify the checked-in C++ data and --report to write a local
visual index to build/wear/catalog.html. With --models, this includes the 3D
renders in its adjacent models directory. Run world-test --fitting from bin
with ../build/wear/models to refresh the album and its fitting.txt manifest.
No changes to bin/Data are needed.
"""
import argparse
import base64
from dataclasses import dataclass, replace
from hashlib import sha256
import json
from pathlib import Path
import struct
import zlib

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "src/ClientPlatform/WearCatalogData.inl"
DATA = ROOT / "bin/Data"

# MGearItem subclasses in MItem.h present in the shipping 78-class table.
# Each digit specifies a cut for that exact zero-based type. Cuts are authored
# from the inventory silhouettes, not substitutes for native item IDs or stats.
# For example a 19/0 soft cap and 19/1 steel helmet share male addon frame 0.
CLOTH = "0000111122223333445544"
CUTS = {
    # Rings, bracelets and armbands: narrow / wide / jewel / filigree.
    # Neck: medallion / cross / star / fang / wing.
    8:  ("戒指", "2200010211323"),
    9:  ("手镯", "0101310221313"),
    10: ("项链", "1303021214243"),
    # Matching tops and legs: light / martial / steel / gilt / heavy / short.
    11: ("上装", CLOTH),
    12: ("长裤", CLOTH),
    13: ("鞋靴", "0120123212"),   # short / laced / plated / high
    14: ("剑", "0011201132331"),
    15: ("刀", "0102120031323"),
    16: ("盾", "001112223310"),  # round / tower / kite / pointed
    17: ("十字架", "00001233123"),
    18: ("手套", "011221223023"),  # soft / cuff / articulated / heavy
    19: ("头盔", "012233344546"),  # cap / shell / goggles / half / full / crest / mask
    20: ("SG", "0000111222333"),
    21: ("SMG", "0011112222333"),
    22: ("AR", "0000111122333"),
    23: ("SR", "0001111222333"),
    26: ("腰带", "0123414"),  # belt / buckle / strap / harness / pouches
    30: ("魔戒", "0101022131233"),
    31: ("魔镯", "110122222012"),
    32: ("暗夜项链", "4330312013400"),
    33: ("血族衣装", "0101222233334433552"),  # coat / fitted / spike / robe / tails / formal
    35: ("权杖", "00112320213"),
    42: ("耳饰", "0011112213211"),  # hoop / drop / jewel / skull
    44: ("拳套", "000011001110122222"),  # glove / spike / claw
    45: ("护身符", "0000000000000"),
    51: ("结婚戒指", "00"),
    52: ("血族结婚戒指", "00"),
    57: ("臂环", "1231312011323"),
    58: ("长靴", "11222333233"),
    59: ("环轮", "0123111022133"),  # ring / disc / edged / crescent
    60: ("环冠", "0001112334224"),  # band / braid / moon / sun / horns
    61: ("魔灵衣装", "011232234134"),  # split / bell / light / heavy / slit
    62: ("挂饰", "3400024200400"),
    63: ("灵戒", "1121013202332"),
    64: ("灵石", "111112222233333"),  # drop / leaf / tablet
    65: ("腕饰", "0113213213" * 3 + "232323333"),  # cuff / tapered / wing / plate
}

# Art direction for the dyeable fabric, polished edges and bright crest. The
# matching human top and trousers share a palette. Silver/gold in the fixed
# RGB565 part of the icon contributes to the final design below. The two
# sexes of an outfit share its colours but keep their own icon and cut.
LINES = {
    1: [
        "395677 b2cae0 df523a", "315861 90c6cc ffaa46", "534877 c3c0ec ed8964",
        "324663 a9d0e6 5ce3eb", "416082 e6d6bf e15540", "384261 b3bacf f0b55c",
        "365794 f0c259 78d5fb", "753630 f0ca72 f7e5ad", "204aa0 f3c25c 62e6ff",
        "4a5f73 c9d8d9 b25346", "373747 d8a764 82cedd",
    ],
    2: [
        "363042 b29cb7 c94862", "59283d c59b96 f45b68", "712038 d79963 ff8f40",
        "3f255c b897cc fd506a", "56243e f0b561 ff6936", "3c264d d18856 fc4e61",
        "6b244d edd2bd ff3153", "8b3039 e5bc8c ffa152", "392b48 c1bfd7 ea505d",
        "4c2543 c89155 e45d3e",
    ],
    4: [
        "794730 e5b36c 7ccd95", "9b502d f2cc7a c2ef6c", "674e8c e1b2dd 8ce5e4",
        "7c7130 ebcb70 81e694", "345e80 c2dcee 54eff2", "4d722d d6ce6e cbef71",
        "414155 b2b8d5 a08ee6", "267350 e1cb7f 7cfbdd", "845329 f7c25b f7f090",
        "6b3f2e f1d9a1 6fefde", "177583 e7c47e 64f6d4", "3c6648 e6ab61 b5ed6e",
    ],
}
ELEMENTS = ("ff6a33", "44c8ff", "99da56")
# Some early pairs share both icon and 2D frame. Distinguish the second
# design of each pair in warm leather, bright teal and violet mail while
# keeping the wearer's corresponding top and trouser colours coordinated.
VARIANTS = {
    (1, 1): "855137 db9969 ffcd5b",
    (1, 3): "217f76 d1e4ca 89f4c8",
    (1, 5): "422f71 c2a8ea ffaf69",
    (2, 1): "892f43 d9a579 f3605e",
}
# The amulets are named for their colours, including a completely indexed one.
AMULETS = "ec3347 4084fa ba54ff f38936 ff80bb 75cafa 87d34e a82e42 5de784 f96925 f3c552 82dc48 9ea6bb".split()


@dataclass(frozen=True)
class Item:
    category: int
    number: int
    name: str
    icon: int
    male: int
    female: int
    style: int
    race: int
    sex: int
    element: int


def read_table(path):
    """Read the exact legacy layout in ITEMTABLE_INFO::LoadFromFile."""
    raw = path.read_bytes()
    cursor = 0

    def unpack(fmt):
        nonlocal cursor
        fields = struct.unpack_from("<" + fmt, raw, cursor)
        cursor += struct.calcsize("<" + fmt)
        return fields

    def string():
        size, = unpack("I")
        if size > len(raw) - cursor:
            raise ValueError(f"Invalid string size at byte {cursor}")
        return unpack(f"{size}s")[0]

    def frame(value):
        return -1 if value == 0xffff else value

    result = []
    n, = unpack("I")
    if n != 78:
        raise ValueError(f"Expected the 78-class client table, found {n}. Review wear classes.")
    for c in range(n):
        count, = unpack("I")
        if c in CUTS and count != len(CUTS[c][1]):
            raise ValueError(f"Class {c}: check cut assignments, found {count} items")
        group = []
        for t in range(count):
            string()  # EName
            name = string()
            string()  # Description
            # 6 frames, 4 sounds, grid, price/weight, 7 stats, requirements,
            # sex, action/silver/hit/count/crit, option count. Legacy has no UseFrameID.
            fields = unpack("6H4H2BIH7i3BHB2B5iB")
            icon, male, female = fields[1], fields[4], fields[5]
            male_only, female_only = fields[-8:-6]
            cursor += fields[-1]  # TYPE_ITEM_OPTION is unsigned char.
            style, element, _, race = unpack("iiHB")
            if c in CUTS:
                if male_only + female_only > 1 or race not in LINES or style not in (0, 1):
                    raise ValueError(f"Unexpected metadata at {c}/{t}")
                if element not in ((0, 1, 2) if c in (64, 65) else (-1,)):
                    raise ValueError(f"Unexpected element at {c}/{t}")
            group.append(Item(c, t, name.decode("gbk", "strict" if c in CUTS else "replace"),
                              icon, frame(male), frame(female), style, race,
                              male_only + 2 * female_only, element))
        result.append(group)
    if cursor != len(raw):
        raise ValueError(f"Unread bytes in {path}: {len(raw) - cursor}")
    return result


def read_icons(folder, selected):
    """Decode CIndexSprite565 runs, preserving fixed RGB and indexed dye stops."""
    blob = (folder / "Item.ispk").read_bytes()
    index = (folder / "Item.ispki").read_bytes()
    count, = struct.unpack_from("<H", blob)
    header, *offsets = struct.unpack(f"<H{count}I", index)
    offsets.append(len(blob))
    if count != header or offsets[0] != 2 or any(b <= a for a, b in zip(offsets, offsets[1:])):
        raise ValueError("Item.ispk and its index disagree")
    icons = {}
    for idx in sorted(selected):
        if idx < 0 or idx >= count:
            raise ValueError(f"Missing inventory icon {idx}")
        pos, limit = offsets[idx:idx + 2]
        w, h = struct.unpack_from("<HH", blob, pos)
        pos += 4
        pixels = {}
        if not w or not h or max(w, h) > 512:
            raise ValueError(f"Unexpected dimensions at icon {idx}")
        for y in range(h):
            length, = struct.unpack_from("<H", blob, pos)
            run = struct.unpack_from(f"<{length}H", blob, pos + 2)
            pos += (length + 1) * 2
            cursor, x = 1, 0
            for _ in range(run[0]):
                skip, indexed = run[cursor:cursor + 2]
                cursor += 2
                x += skip
                for stop in run[cursor:cursor + indexed]:
                    if stop >= 30:
                        raise ValueError(f"Unexpected colour index {stop} in icon {idx}")
                    pixels[x, y] = stop
                    x += 1
                cursor += indexed
                fixed = run[cursor]
                cursor += 1
                for c in run[cursor:cursor + fixed]:
                    pixels[x, y] = ((c >> 11) * 255 // 31, ((c >> 5) & 63) * 255 // 63,
                                    (c & 31) * 255 // 31)
                    x += 1
                cursor += fixed
            if cursor != length or x > w:
                raise ValueError(f"Invalid row in icon {idx} at y={y}")
        if pos != limit or not pixels:
            raise ValueError(f"Incomplete frame {idx}")
        icons[idx] = w, h, pixels
    return icons


def mix(a, b, percent):
    return tuple((x * (100 - percent) + y * percent + 50) // 100 for x, y in zip(a, b))


def hexrgb(v):
    return bytes(v).hex()


def sample(pixels):
    """Extract broad material and vivid accent hues without baking icon shadows."""
    fixed = [v for v in pixels.values() if isinstance(v, tuple)]
    dye = (100 * (len(pixels) - len(fixed)) + len(pixels) // 2) // len(pixels)
    # Weight the midtones, ignoring nearly black outlines and white speculars.
    material = [p for p in fixed if 44 <= max(p) <= 225]
    bright = [p for p in fixed if max(p) >= 100 and max(p) - min(p) >= 40]

    def hue(group, target):
        if not group:
            return None
        rgb = tuple(sum(c) for c in zip(*group))
        return tuple((value * target + max(rgb) // 2) // max(rgb) for value in rgb)

    return dye, hue(material, 122), hue(bright, 227)


def design(item, coverage):
    c, t = item.category, item.number
    # Rank within the same line. Paired sex variants and fire/water/earth
    # wristlets share detailing. This is not a level or an equipment bonus.
    number, count = t, len(CUTS[c][1])
    if c in (11, 12, 33):
        number, count = t // 2, (count + 1) // 2
    if c == 64:
        number, count = t % 5, 5
    elif c == 65:
        number, count = (t % 10 if t < 30 else 10 + t % 2 if t < 36 else 12), 13
    tier = 3 if item.style else 4 * number // count
    palette = LINES[item.race]
    line = number if c in (11, 12, 33, 61) else number * (len(palette) - 1) // (count - 1)
    colors = palette[line]
    if c in (11, 12, 33):
        colors = VARIANTS.get((item.race, line), colors)
    base, trim, accent = [tuple(bytes.fromhex(v)) for v in colors.split()]
    dye, material, detail = coverage
    if c == 12:
        base = mix(base, (26, 32, 47), 21)
    if material:
        # Desaturated fixed pixels are often bare steel, not a fabric colour.
        if c in (11, 12, 33, 61):
            weight = (100 - dye) // 5
        elif c in (45, 64):
            weight = 0
        else:
            weight = 3 * (100 - dye) // 4
        base = mix(base, material, weight)
    if detail:
        brightness = mix(detail, (255, 239, 215), 34)
        trim = mix(trim, brightness, 23 if c in (11, 12, 33, 61) else 47)
        if c not in (11, 12, 33, 61):
            accent = mix(accent, detail, 52)
    if item.element >= 0:
        accent = tuple(bytes.fromhex(ELEMENTS[item.element]))
        base = mix(base, accent, 55 if c == 64 else 30)
    if c == 45:
        accent = tuple(bytes.fromhex(AMULETS[t]))
        base = mix(accent, (25, 17, 47), 34)
    return int(CUTS[c][1][t]), tier, dye, hexrgb(base), hexrgb(trim), hexrgb(accent)


def generate(table, designs):
    offsets = [0]
    lines = []
    for c, group in enumerate(table):
        if c in CUTS:
            for i in group:
                cut, tier, dye, base, trim, accent = designs[i]
                # Byte escapes keep the header independent of the old Windows codepage.
                name = "".join(f"\\x{v:02x}" for v in i.name.encode("utf-8"))
                lines.append(f"        {{{c},{i.number},{i.icon},{i.male},{i.female},"
                             f"{i.style},{i.race},{i.sex},{cut},{tier},{i.element},{dye},"
                             f'0x{base},0x{trim},0x{accent},"{name}"}},')
        offsets.append(len(lines))
    for start in range(len(offsets) - 1):
        if start in CUTS and offsets[start + 1] - offsets[start] != len(CUTS[start][1]):
            raise ValueError(f"Missing design in class {start}")
    return (
        "// Generated by tools/wear_catalog.py from Item.inf and Ui/spk/Item.ispk.\n"
        "// Edit the design rules there. Included inside namespace WearCatalog.\n"
        f"constexpr int categoryCount = {len(table)};\n"
        "constexpr int offsets[categoryCount + 1] = {\n" +
        "".join("    " + ", ".join(map(str, offsets[i:i+16])) + ",\n"
                for i in range(0, len(offsets), 16)) +
        "};\n\n"
        f"inline const std::array<Entry, {len(lines)}>& entries() {{\n"
        f"    static const std::array<Entry, {len(lines)}> data = {{{{\n" +
        "\n".join(lines) + "\n"
        "    }};\n"
        "    return data;\n"
        "}\n"
    ).encode("ascii")


def icon_url(icon):
    """Emit a lossless PNG of a decoded frame for optional local QA.

    Index 0..29 is an unbound dye ramp, shown in neutral grey to distinguish
    it from the RGB565 pixels. Live material colours come from the player.
    """
    w, h, pixels = icon
    raw = bytearray()
    for y in range(h):
        raw.append(0)  # PNG scanline filter
        for x in range(w):
            color = pixels.get((x, y))
            if color is None:
                raw.extend((0, 0, 0, 0))
                continue
            if isinstance(color, int):
                color = (255 - color * 255 // 29,) * 3
            raw.extend(color)
            raw.append(255)

    def chunk(tag, payload):
        return struct.pack(">I", len(payload)) + tag + payload + struct.pack(">I", zlib.crc32(tag + payload))

    image = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
             + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))
    return "data:image/png;base64," + base64.b64encode(image).decode("ascii")


def validate_preview(path, checksum=None):
    """Ensure all model links point to complete 512-square transparent PNGs."""
    with path.open("rb") as source:
        if checksum is not None:
            if zlib.crc32(source.read()) != checksum:
                raise ValueError(f"Render differs from the fitting run at {path}")
            source.seek(0)
        if source.read(8) != b"\x89PNG\r\n\x1a\n":
            raise ValueError(f"Expected a PNG file at {path}")
        pixels = False
        first = True
        while True:
            header = source.read(8)
            if len(header) != 8:
                raise ValueError(f"Incomplete PNG file at {path}")
            length, tag = struct.unpack(">I4s", header)
            chunk = source.read(length)
            crc = source.read(4)
            if len(chunk) != length or crc != struct.pack(">I", zlib.crc32(tag + chunk)):
                raise ValueError(f"Invalid PNG chunk at {path}")
            if first or tag == b"IHDR":
                if (not first or tag != b"IHDR" or length != 13 or
                        struct.unpack(">IIBB", chunk[:10]) != (512, 512, 8, 6)):
                    raise ValueError(f"Expected a 512x512 RGBA8 render at {path}")
                first = False
            if tag == b"IDAT":
                pixels = True
            if tag == b"IEND":
                if not pixels or source.read(1):
                    raise ValueError(f"Invalid PNG termination at {path}")
                break


def verify_models(directory, items):
    """Accept old complete albums, but never mix files from a partial new run."""
    manifest = directory / "fitting.txt"
    by_key = {row["key"]: row for row in items}
    item_keys = set(by_key)
    keys = {f"base-{k}" for k in range(5)} | item_keys
    current = manifest.exists()
    sets = current or any(directory.glob("set-*.png"))
    modes = ["set", "dye", "back", "ceremony"] + [f"pose-{p}" for p in range(8)]
    if current:
        modes.extend(("side", "portrait"))
    elif any(directory.glob("set-*-side.png")) or any(directory.glob("set-*-portrait.png")):
        raise ValueError(f"Missing fitting manifest {manifest}, rerun world-test --fitting")
    if sets:
        keys.update(f"set-{k}" + ("" if mode == "set" else "-" + mode)
                    for k in range(5) for mode in modes)

    checksums, showcase = {}, None
    if current:
        lines = manifest.read_text(encoding="ascii").splitlines()
        if not lines or lines[0] != "FITTING 1" or lines[-1] != "END":
            raise ValueError(f"Unfinished fitting run in {directory}, rerun world-test --fitting")
        showcase = [{} for _ in range(5)]
        for line in lines[1:-1]:
            key, crc, *worn = line.split()
            if key not in keys or key in checksums or not item_keys.issuperset(worn):
                raise ValueError(f"Unexpected or duplicate fitting entry {line}")
            checksums[key] = int(crc)
            if key.startswith("set-"):
                _, number, *variant = key.split("-", 2)
                k = int(number)
                race, sex = 1 << (k // 2), 1 if k in (0, 2) else 2
                parts = [by_key[item] for item in worn]
                if (len(parts) < 2 or len(set(worn)) != len(parts) or
                        not any(part["category"] in (11, 33, 61) for part in parts) or
                        any(part["race"] != race or part["sex"] not in (0, sex) for part in parts)):
                    raise ValueError(f"Incomplete or incompatible outfit in {line}")
                showcase[k][variant[0] if variant else "set"] = worn
            elif worn != ([] if key.startswith("base-") else [key]):
                raise ValueError(f"Wrong equipment in {line}")
        if keys != checksums.keys():
            raise ValueError(f"Missing fitting entries {sorted(keys - checksums.keys())}")
        for k, looks in enumerate(showcase):
            if any(looks[mode] != looks["set"] for mode in ("dye", "side", "back", "portrait")):
                raise ValueError(f"Outfit changed between views for set-{k}")
            if len({checksums[f"set-{k}{suffix}"] for suffix in
                    ("", "-dye", "-side", "-back", "-portrait", "-ceremony")}) != 6:
                raise ValueError(f"Repeated fitting views for set-{k}")
    for key in sorted(keys):
        validate_preview(directory / (key + ".png"), checksums.get(key))
    print(f"Verified {len(keys)} model PNGs" + (" with fitting manifest" if current else " (legacy album)"))
    return sets, showcase


def report(data, table, designs, icons, models):
    destination = ROOT / "build/wear/catalog.html"
    paths = ("Info/zh-CN/Item.inf", "Ui/spk/Item.ispk", "Ui/spk/Item.ispki")
    items = []
    for item, (cut, tier, dye, base, trim, accent) in designs.items():
        items.append(dict(key=f"{item.category}-{item.number}", category=item.category,
                          number=item.number, name=item.name, icon=item.icon,
                          male=item.male, female=item.female, sex=item.sex, race=item.race,
                          element=item.element, cut=cut, tier=tier, dye=dye,
                          colors=[base, trim, accent]))
    sets, showcase = verify_models(destination.parent / "models", items) if models else (False, None)
    payload = dict(models=models, sets=sets, showcase=showcase, items=items,
                   classes={key: value[0] for key, value in CUTS.items()},
                   icons={idx: icon_url(icon) for idx, icon in icons.items()},
                   classCount=len(table), itemCount=sum(map(len, table)),
                   sources={path: sha256((data / path).read_bytes()).hexdigest() for path in paths})
    # Embed the icon once even when several equipment types share it.
    serialized = json.dumps(payload, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")
    template = Path(__file__).with_suffix(".html").read_text(encoding="utf-8")
    destination.parent.mkdir(exist_ok=True, parents=True)
    destination.write_bytes(template.replace("<!--WEAR_DATA-->", serialized).encode("utf-8"))
    print(destination)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", type=Path, default=DATA, help="Path to client Data directory")
    parser.add_argument("--check", action="store_true", help="Reject stale C++ data without writing it")
    parser.add_argument("--report", action="store_true", help="Create a self-contained Chinese visual index")
    parser.add_argument("--models", action="store_true", help="Include all renders from build/wear/models in the report")
    args = parser.parse_args()
    table = read_table(args.data / "Info/zh-CN/Item.inf")
    standard = args.data / "Info/Item.inf"
    if args.check and standard.exists():
        # Only the display strings should differ after switching languages.
        source = read_table(standard)
        for c in CUTS:
            for src, local in zip(source[c], table[c]):
                if replace(src, name=local.name) != local:
                    raise ValueError(f"Visual metadata differs between languages at {c}/{local.number}")
    items = [item for c, group in enumerate(table) if c in CUTS for item in group]
    icons = read_icons(args.data / "Ui/spk", {item.icon for item in items})
    samples = {idx: sample(pixels) for idx, (_, _, pixels) in icons.items()}
    designs = {item: design(item, samples[item.icon]) for item in items}
    generated = generate(table, designs)
    if not OUTPUT.exists() or generated != OUTPUT.read_bytes().replace(b"\r\n", b"\n"):
        if args.check:
            raise SystemExit(f"{OUTPUT.name} is out of date. Regenerate with tools/wear_catalog.py")
        OUTPUT.write_bytes(generated)
    print(f"classes={len(table)} items={sum(map(len,table))} equipment_classes={len(CUTS)} "
          f"wearables={len(items)} icons={len(icons)}")
    for race, title in ((1, "Slayer"), (2, "Vampire"), (4, "Ousters")):
        print(title, sum(i.race == race for i in items))
    if args.report or args.models:
        report(args.data, table, designs, icons, args.models)


if __name__ == "__main__":
    main()
