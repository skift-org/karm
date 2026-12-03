import dataclasses as dc
import change_case


def splitRecord(s: str) -> list[dict[str, str]]:
    res = []
    for group in s.split("%%"):
        record = {}
        prevKey = ""
        for line in group.strip().split("\n"):
            if ":" in line:
                key, value = line.split(":", 1)
                key = key.strip()
                record[key] = value.strip()
                prevKey = key
            else:
                record[prevKey] += line
        res.append(record)
    return res


with open("src/karm-i18n/res/language-subtag-registry.txt", "r") as f:
    records = splitRecord(f.read())
    for r in records:
        if "Type" not in r or r["Type"] != "language":
            continue
        print(r)
