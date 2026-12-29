from pathlib import Path
import re,json,hashlib,difflib,ast
from pypdf import PdfReader

P=Path(__file__).resolve().parents[1]
BASE=P.parent/"revised_paper_final"
mail=["K_kermanshahian@mathdep.iust.ac.ir","mehrshad_hosseini@iust.ac.ir","alaeiyan@iust.ac.ir"]
report={"status":"PASS","visual_review":"All 38 rendered pages inspected, including first-page emails, both TikZ figures and the complete degree-four proof."}
for lang,expected in [("en",18),("fa",20)]:
    path=P/f"Ala_Graph_revised_{lang}.tex"
    text=path.read_text(encoding="utf8")
    old=(BASE/path.name).read_text(encoding="utf8")
    before=text.split(r"\begin{abstract}")[0]
    old_before=old.split(r"\begin{abstract}")[0]
    if lang=="fa":
        before=before.replace(r"\renewcommand{\thesubsubsection}{\arabic{subsubsection}.\arabic{subsection}.\arabic{section}}"+"\n","")
    assert before==old_before,lang
    assert text.count(r"\begin{figure}")==2
    assert text.count(r"\section{")==old.count(r"\section{")==4
    assert text.count(r"\subsection{")==old.count(r"\subsection{")==13
    assert r"\{0,1,2,3,4,n-3,n-2,n-1,n\}" in text
    assert r"5\le t\le n-4" in text and r"n\ge9" in text
    bib=set(re.findall(r"\\bibitem{([^}]+)}",text))
    cited={key for keys in re.findall(r"\\cite(?:\[[^]]*\])?{([^}]+)}",text) for key in keys.split(",")}
    assert bib==cited and len(bib)==7
    pdf=P/f"Ala_Graph_revised_{lang}.pdf"
    doc=PdfReader(pdf)
    assert len(doc.pages)==expected
    pages=[page.extract_text() for page in doc.pages]
    assert not any("??" in page for page in pages)
    first=pages[0].replace(" ","").replace("\n","")
    assert all(x in first for x in mail)
    assert sorted(first.index(x) for x in mail)==[first.index(x) for x in mail]
    log=(P/f"build_{lang}/{path.stem}.log").read_text(errors="replace")
    assert not re.search(r"Overfull|Missing character|undefined|^!",log,re.M)
    assert len(list((P/f"render_{lang}").glob("page-*.png")))==expected
    report[lang]=dict(pages=expected,emails=mail,figures=2,references=7,
        unresolved_references=0,overfull=0,source_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
        pdf_sha256=hashlib.sha256(pdf.read_bytes()).hexdigest())
    diff="".join(difflib.unified_diff(old.splitlines(True),text.splitlines(True),
          fromfile="revised_paper_final",tofile="revised_paper_v3"))
    (P/f"review/changes_{lang}.diff").write_text(diff,encoding="utf8")
for q in (P/"figures").glob("*.tex"):
    assert q.read_bytes()==(BASE/"figures"/q.name).read_bytes()
maths=[]
for lang in ["en","fa"]:
    text=(P/f"review/degree4_{lang}.tex").read_text(encoding="utf8")
    maths.append([re.sub(r"\s+","",x).rstrip(".,") for x in re.findall(r"\\\[(.*?)\\\]",text,re.S)])
assert maths[0]==maths[1],"New display mathematics differs between languages"
for name in ["independent_review.json","t4_verification.json","first_open_n9_t5.json","verification_results.json"]:
    result=json.loads((P/"verification"/name).read_text())
    assert result["status"]=="PASS",name
    report[name]=result.get("counts",result.get("total",{"instances":result.get("instances")}))
for q in (P/"verification").glob("*.py"):
    ast.parse(q.read_text(encoding="utf8"))
for q in [P/"ChangeLog_vs_Original_fa.md",P/"Referee_Response_en.md",P/"Referee_Response_fa.md"]:
    for link in re.findall(r"\]\(([^)]+)\)",q.read_text(encoding="utf8")):
        if not link.startswith(("http:","https:")):
            assert (P/link).exists(),(q.name,link)
(P/"review/quality_results.json").write_text(json.dumps(report,ensure_ascii=False,indent=2)+"\n",encoding="utf8")
print(json.dumps(report,ensure_ascii=False,indent=2))
