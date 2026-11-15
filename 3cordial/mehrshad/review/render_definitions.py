from pathlib import Path
import pdfplumber
root=Path(r'C:\Me\Graceful\3cordial\mehrshad')
for file,page,out in [('Characteristics_and_eigenvalues_of_the_newly_defin_250404_131455.pdf',1,'ala_definition_page.png'),('e495fea94a03561c72059a7c6cc2b32bd44e.pdf',1,'equitable_definition_page.png')]:
 with pdfplumber.open(root/'Book'/file) as pdf:
  pdf.pages[page].to_image(resolution=125).save(root/'review'/out)
 print(out)
