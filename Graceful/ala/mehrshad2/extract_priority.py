from pathlib import Path
from pypdf import PdfReader
out=Path(r'C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2\audit\pdf_text')
for p in [Path(r'C:\0Me\IUST\Graceful\Graceful\ala\mehrshad\presentations\2305.01582v3.pdf'),Path(r'C:\0Me\IUST\Graceful\Book\references\Characteristics_and_eigenvalues_of_the_newly_defin_250404_131455.pdf')]:
 r=PdfReader(p); target=out/(p.stem+'.txt'); target.write_text('\n\n'.join(f'=== PAGE {i+1} ===\n'+(x.extract_text() or '') for i,x in enumerate(r.pages)),encoding='utf-8'); print(target,len(r.pages),flush=True)
