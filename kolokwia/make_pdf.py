#!/usr/bin/env python3
"""Robi ładny PDF z treścią kolokwium na podstawie jego README.md.

    python3 make_pdf.py CPP_2026Z_K1_18-12      # -> CPP_2026Z_K1_18-12/CPP_2026Z_K1_18-12.pdf
    python3 make_pdf.py CPP_2026Z_K1_*          # wszystkie

Każde "## Zadanie ..." trafia do nierozrywalnego bloku: zadanie, które nie mieści się
na stronie, przechodzi w całości na następną. Wymaga xelatex (TeX Live).
Obsługiwany Markdown: nagłówki #/##, akapity, listy (- oraz 1.) z wcięciami,
bloki ```kodu```, `kod`, **pogrubienie**, *kursywa*/_kursywa_ i [linki](url).
"""

import re
import subprocess
import sys
import tempfile
from pathlib import Path

PREAMBLE = r"""\documentclass[11pt,a4paper]{article}
\usepackage[margin=2.2cm,top=2cm,bottom=2.2cm]{geometry}
\usepackage{fontspec}
\setmonofont{DejaVu Sans Mono}[Scale=0.82]
\usepackage[shorthands=off,polish]{babel}
\usepackage{xcolor}
\usepackage{enumitem}
\usepackage{listings}
\usepackage[most]{tcolorbox}
\usepackage[hidelinks]{hyperref}
\setlist{itemsep=1pt,topsep=3pt,parsep=0pt}
\setlength{\parindent}{0pt}
\setlength{\parskip}{4pt}
\definecolor{codebg}{HTML}{F6F8FA}
\definecolor{codeframe}{HTML}{D0D7DE}
\lstset{language=C++,basicstyle=\ttfamily\small,columns=fullflexible,keepspaces=true,
  keywordstyle=\color{blue!70!black}\bfseries,stringstyle=\color{red!60!black},
  commentstyle=\color{green!45!black}\itshape,showstringspaces=false,
  backgroundcolor=\color{codebg},frame=single,rulecolor=\color{codeframe},
  framesep=4pt,xleftmargin=4pt,xrightmargin=4pt,aboveskip=6pt,belowskip=6pt,
  extendedchars=true,escapeinside={(*}{*)},
  morekeywords={override,nullptr,constexpr,noexcept,size_t}}
\newtcolorbox{zadanie}[1]{blank,unbreakable,before skip=10pt,after skip=4pt,
  before upper={{\Large\bfseries #1\par}\vspace{4pt}}}
\begin{document}
"""

TEX_SPECIAL = {
    "\\": r"\textbackslash{}", "{": r"\{", "}": r"\}", "$": r"\$", "&": r"\&",
    "#": r"\#", "^": r"\^{}", "_": r"\_", "%": r"\%", "~": r"\textasciitilde{}",
}


def esc(s: str) -> str:
    return "".join(TEX_SPECIAL.get(c, c) for c in s)


def inline(text: str) -> str:
    """Markdown w linii -> LaTeX."""
    text = re.sub(r":[a-z_]+:", "", text)  # emoji typu :book:
    # Kod i linki zamieniamy na znaczniki, stylujemy całość (pogrubienie może
    # obejmować `kod`), a na końcu wstawiamy gotowy LaTeX w miejsce znaczników.
    parts: list[str] = []

    def keep(latex: str) -> str:
        parts.append(latex)
        return f"\x00{len(parts) - 1}\x00"

    def token(m: re.Match) -> str:
        if m.group(1) is not None:
            return keep(r"\texttt{" + esc(m.group(1)) + "}")
        url = m.group(3).replace("%", r"\%").replace("#", r"\#")
        return keep(r"\href{" + url + "}{" + inline(m.group(2)) + "}")

    text = re.sub(r"`([^`]+)`|\[([^\]]+)\]\(([^)]+)\)", token, text)
    text = styled(text)
    return re.sub(r"\x00(\d+)\x00", lambda m: parts[int(m.group(1))], text)


def styled(s: str) -> str:
    s = esc(s)
    s = re.sub(r"\*\*(.+?)\*\*", r"\\textbf{\1}", s)
    s = re.sub(r"(?<![\w\\])\*(.+?)\*(?!\w)", r"\\textit{\1}", s)
    s = re.sub(r"(?<![\w\\])\\_(.+?)\\_(?!\w)", r"\\textit{\1}", s)
    s = s.replace(" - ", " -- ")
    return s


def code_line(line: str) -> str:
    # listings w XeLaTeX źle składa znaki spoza ASCII: wstawiamy je przez escape.
    return re.sub(r"[^\x00-\x7f]+", lambda m: "(*" + esc(m.group(0)) + "*)", line)


LIST_RE = re.compile(r"^(\s*)([-*]|\d+\.)\s+(.*)$")


def convert(md: str) -> str:
    lines = md.splitlines()
    out = [PREAMBLE]
    para: list[str] = []
    stack: list[tuple[int, str]] = []  # (wcięcie, środowisko)
    in_task = False
    i = 0

    def flush_para():
        if para:
            out.append(inline(" ".join(para)) + "\n")
            para.clear()

    def close_lists(indent=-1):
        while stack and stack[-1][0] > indent:
            out.append(r"\end{" + stack.pop()[1] + "}")

    while i < len(lines):
        line = lines[i]
        if line.startswith("```"):
            flush_para()
            lang = line[3:].strip()
            body = []
            i += 1
            while i < len(lines) and not lines[i].startswith("```"):
                body.append(code_line(lines[i]))
                i += 1
            opt = "" if lang.lower() in ("c++", "cpp") else "[language={}]"
            # w liście kod ląduje w bieżącym punkcie
            out.append(r"\begin{lstlisting}" + opt)
            out.extend(body)
            out.append(r"\end{lstlisting}")
            i += 1
            continue
        if line.startswith("# "):
            flush_para(); close_lists()
            out.append(r"{\LARGE\bfseries " + inline(line[2:].strip()) + r"\par}\vspace{4pt}")
        elif line.startswith("## "):
            flush_para(); close_lists()
            if in_task:
                out.append(r"\end{zadanie}")
            out.append(r"\begin{zadanie}{" + inline(line[3:].strip()) + "}")
            in_task = True
        elif m := LIST_RE.match(line):
            flush_para()
            indent = len(m.group(1).expandtabs(4))
            env = "enumerate" if m.group(2)[0].isdigit() else "itemize"
            close_lists(indent)
            if not stack or stack[-1][0] < indent:
                stack.append((indent, env))
                out.append(r"\begin{" + env + "}")
            item = [m.group(3).strip()]
            # kontynuacja punktu w kolejnych liniach (wcięta, nie nowy punkt)
            while (i + 1 < len(lines) and lines[i + 1].strip()
                   and not LIST_RE.match(lines[i + 1]) and lines[i + 1].startswith(" ")
                   and not lines[i + 1].lstrip().startswith("```")):
                i += 1
                item.append(lines[i].strip())
            out.append(r"\item " + inline(" ".join(item)))
        elif not line.strip():
            flush_para()
            # lista kończy się, gdy następna niepusta linia nie jest punktem ani wcięciem
            j = i + 1
            while j < len(lines) and not lines[j].strip():
                j += 1
            if stack and (j >= len(lines) or not (LIST_RE.match(lines[j]) or lines[j].startswith(" "))):
                close_lists()
        else:
            if stack and not line.startswith(" "):
                close_lists()
            para.append(line.strip())
        i += 1

    flush_para(); close_lists()
    if in_task:
        out.append(r"\end{zadanie}")
    out.append(r"\end{document}")
    return "\n".join(out) + "\n"


def build(folder: Path) -> None:
    folder = folder.resolve()
    tex = convert((folder / "README.md").read_text(encoding="utf-8"))
    with tempfile.TemporaryDirectory() as tmp:
        (Path(tmp) / "kolokwium.tex").write_text(tex, encoding="utf-8")
        r = subprocess.run(["xelatex", "-interaction=nonstopmode", "-halt-on-error", "kolokwium.tex"],
                           cwd=tmp, capture_output=True, text=True)
        if r.returncode != 0:
            err = [l for l in r.stdout.splitlines() if l.startswith("!")]
            sys.exit(f"{folder.name}: błąd LaTeX-a: {err[:3]}")
        (folder / f"{folder.name}.pdf").write_bytes((Path(tmp) / "kolokwium.pdf").read_bytes())
    print(f"{folder.name}/{folder.name}.pdf")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    for arg in sys.argv[1:]:
        build(Path(arg))
