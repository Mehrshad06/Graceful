"""Check delivered certificate consistency and the compiled one-page proof."""
from pathlib import Path
import hashlib
import json
from pypdf import PdfReader

ROOT=Path(__file__).resolve().parent

def main():
    files=['verification.json','bad_certificates.json','vector_results.json',
           'quartic_results.json','conditional_results.json']
    records={name:json.loads((ROOT/name).read_text(encoding='utf-8')) for name in files}
    assert all(record['status']=='PASS' for record in records.values())
    counts=records['verification.json']['counts']
    assert counts['graphs']==2740 and counts['random_graphs']==2328
    assert counts['bad_global_minimizers']==70
    assert counts['unrepaired_any_swap']==counts['unrepaired_equal_phi_swap']==0
    assert records['bad_certificates.json']['bad_graphs_independently_repaired']==10
    assert records['conditional_results.json']['counts']['graphs']==560
    assert records['quartic_results.json']['counts']['quartic_minimizers_checked']==384
    pdf=ROOT/'short_quartic_proof.pdf'
    assert len(PdfReader(pdf).pages)==1
    log=(ROOT/'short_quartic_proof.log').read_text(encoding='utf-8')
    assert not any(term in log for term in ('Overfull','undefined','Missing character'))
    report=(ROOT/'report_fa.md').read_text(encoding='utf-8')
    assert all(term in report for term in ('۲٬۷۴۰','۲٬۳۲۸','۳۰۴٬۹۲۸٬۶۹۶','۶۶۳٬۸۱۴','سطح C','سطح A'))
    snapshot={'status':'PASS','proof_pdf_pages':1,'compiler_diagnostics':'PASS',
              'proof_pdf_sha256':hashlib.sha256(pdf.read_bytes()).hexdigest(),
              'report_sha256':hashlib.sha256((ROOT/'report_fa.md').read_bytes()).hexdigest(),
              'certificate_sha256':{name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in files},
              'counts':counts}
    (ROOT/'final_quality.json').write_text(json.dumps(snapshot,indent=2),encoding='utf-8')
    print(json.dumps(snapshot))

if __name__=='__main__':main()
