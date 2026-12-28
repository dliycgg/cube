import re
from pathlib import Path
import docx


def balance_parentheses(text: str) -> str:
    depth = 0
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")" and depth > 0:
            depth -= 1
    if depth > 0:
        text += ")" * depth
    return text


def extract_oll_formulas(docx_path: str, output_path: Path) -> None:
    doc = docx.Document(docx_path)
    seen_tc = set()
    lines = []

    for table in doc.tables:
        for row in table.rows:
            for cell in row.cells:
                if cell._tc in seen_tc:
                    continue
                seen_tc.add(cell._tc)

                paras = [p.text.strip() for p in cell.paragraphs if p.text.strip()]
                if not paras:
                    continue

                header = paras[0].replace("=", ":")
                match = re.match(r"^\s*(\d+)\s*(?::|---|$)", header)
                number_prefix = match.group(1) if match else ""

                formula = paras[-1] if len(paras) >= 2 else ""
                formula = formula.replace("’", "'").strip()
                formula = balance_parentheses(formula)

                if formula:
                    line = f"{number_prefix} {formula}" if number_prefix else formula
                    lines.append(line)

    output_path.parent.mkdir(parents=True, exist_ok=True)
    output_path.write_text("\n".join(lines) + ("\n" if lines else ""), encoding="utf-8")


if __name__ == "__main__":
    desktop_output = Path.home() / "Desktop" / "formulas.txt"
    source_file = Path.home() / "Desktop" / "oll-arrange.docx"
    extract_oll_formulas(source_file, desktop_output)
    print(f"Saved to: {desktop_output}")