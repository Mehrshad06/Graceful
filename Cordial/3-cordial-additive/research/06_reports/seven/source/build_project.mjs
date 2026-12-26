import fs from 'node:fs';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {createRequire} from 'node:module';
const runtime='C:/Program Files/WindowsApps/OpenAI.CodexPrimaryRuntime.v26-1215-108-0_26.1215.108.0_x64__3k8sg7r9htsxt';
const deps=process.env.CODEX_NODE_MODULES || runtime+'/dependencies/node/node_modules';
const rendererModules=process.env.ALA_RENDERER_MODULES || 'C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/06_reports/continuation_20261216_twisted_blocks/source/tooling/node_modules';
const {chromium}=createRequire(rendererModules+'/playwright-core/package.json')('playwright-core');
const {marked}=await import(pathToFileURL(rendererModules+'/marked/lib/marked.esm.js'));
const root='C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research';
const proofRoot=root+'/01_proofs';
const pdfRoot=root+'/06_reports/pdf_source';
const katex=createRequire(pdfRoot+'/vendor/package/package.json')(pdfRoot+'/vendor/package/dist/katex.js');
const out=path.resolve(process.env.ALA_REPORT_OUTPUT || 'C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/06_reports/seven/rebuilt');
const src=out+'/source';fs.mkdirSync(src,{recursive:true});
const read=p=>fs.readFileSync(p,'utf8').replace(/^\uFEFF/,'');
const asset=fs.readFileSync('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/06_reports/seven/source/logo.png').toString('base64');
const cssKatex=read(pdfRoot+'/vendor/package/dist/katex.min.css').replace(/url\(([^)]+)\)/g,(_,p)=>{
 const s=p.replace(/['"]/g,''); const file=path.join(pdfRoot+'/vendor/package/dist',s);
 const mime=s.endsWith('woff2')?'font/woff2':s.endsWith('woff')?'font/woff':'font/ttf';
 return `url(data:${mime};base64,${fs.readFileSync(file).toString('base64')})`;
});
let mathCount=0;
function math(s,display=false){mathCount++;s=s.replaceAll('\\text{حذف‌شده}','\\mathrm{removed}').replaceAll('\\text{مجموع}','\\mathrm{total}').replaceAll('\\text{ برای }','\\text{ for }').replaceAll('\\text{ یا }','\\text{ or }').replaceAll('\\text{ در }','\\text{ if }');return katex.renderToString(s.trim(),{displayMode:display,throwOnError:true,strict:false,output:'html'});}
function md(s){let tokens=[];
 s=s.replace(/\u2212/g,'-').replace(/\u2013|\u2014/g,'-');
 s=s.replace(/\\\[([\s\S]*?)\\\]/g,(_,t)=>{let i=tokens.length;tokens.push(`<div class="equation">${math(t,true)}</div>`);return `\n\nMATHBLOCK${i}TOKEN\n\n`;});
 s=s.replace(/\\\(([\s\S]*?)\\\)/g,(_,t)=>{let i=tokens.length;tokens.push(`<span dir="ltr" class="math">${math(t)}</span>`);return `MATHINLINE${i}TOKEN`;});
 s=s.replace(/\$([^$\n]+?)\$/g,(_,t)=>{let i=tokens.length;tokens.push(`<span dir="ltr" class="math">${math(t)}</span>`);return `MATHINLINE${i}TOKEN`;});
 let h=marked.parse(s);h=h.replace(/<p>MATHBLOCK(\d+)TOKEN<\/p>/g,(_,i)=>tokens[i]);h=h.replace(/MATH(?:BLOCK|INLINE)(\d+)TOKEN/g,(_,i)=>tokens[i]);
 return h;
}
const css=`@page{size:A4;margin:23mm 23mm 22mm}*{box-sizing:border-box}body{direction:rtl;font-family:Tahoma,Arial,sans-serif;color:#000;font-size:11.3pt;line-height:1.95;margin:0}h1{font-size:17pt;line-height:1.7;margin:0 0 8mm}h2{font-size:13pt;line-height:1.7;margin:4mm 0 3mm}h3{font-size:11.8pt}h1,h2,h3{break-after:avoid}p{margin:0 0 3.3mm;text-align:justify;orphans:3;widows:3}a{color:inherit;text-decoration:none}strong{font-weight:bold}.sheet,.appendix{break-before:page}.sheet:first-child{break-before:auto}.equation{direction:ltr;text-align:center;margin:3mm 0;line-height:1.5;break-inside:avoid;font-size:11.3pt}.katex{font-size:1.08em}.katex-display{margin:0.45em 0}.math{direction:ltr;display:inline-block;unicode-bidi:isolate}table{width:100%;border-collapse:collapse;font-size:10pt;line-height:1.7;margin:4mm 0;break-inside:avoid}td,th{border:1px solid #888;padding:1.7mm;text-align:center}th{background:#f6f6f6}pre{direction:ltr;text-align:left;font:8.8pt/1.5 Consolas,monospace;white-space:pre-wrap;overflow-wrap:anywhere;border:1px solid #bbb;padding:3mm;break-inside:avoid}code{font-family:Consolas,monospace;font-size:.88em;unicode-bidi:isolate;direction:ltr;overflow-wrap:anywhere}ul,ol{padding-right:6mm}li{margin-bottom:2mm}blockquote{margin:3mm 0;padding:2mm 4mm;border-right:2px solid #888}figure{margin:4mm 0;text-align:center;break-inside:avoid}svg{width:100%;max-height:55mm}.caption{font-size:9pt;text-align:center}.cover{height:245mm;text-align:center;break-after:page;padding-top:3mm;position:relative}.cover img{width:34mm;height:auto;display:block;margin:0 auto 8mm}.cover .faculty{font-size:14pt;margin-bottom:17mm}.cover h1{font-size:18pt;margin-bottom:8mm}.cover p{text-align:center;font-size:13pt;line-height:2.2}.cover .supervisor{margin-top:25mm}.cover .date{position:absolute;bottom:7mm;left:0;right:0}.appendix{font-size:10.2pt;line-height:1.8}.appendix .equation{font-size:10.3pt}.appendix table{direction:ltr;font-size:8.5pt;line-height:1.45}.appendix td,.appendix th{padding:1mm .7mm}.appendix .tail-table{font-size:9.5pt}.appendix h1{font-size:16pt}.appendix h2{font-size:12.5pt}.source{font-size:9pt;color:#555;direction:ltr;text-align:left}.toc p{margin-bottom:1.0mm;font-size:10.2pt;line-height:1.54}.resultmap{font-size:10.7pt;line-height:1.8}.resultmap table{font-size:9.5pt} @media print{body{-webkit-print-color-adjust:exact;print-color-adjust:exact}}`;
function cover(title,sub=''){return `<section class="cover"><img src="data:image/png;base64,${asset}"><div class="faculty">دانشکدهٔ ریاضی و علوم کامپیوتر</div><h1>${title}</h1>${sub?`<p>${sub}</p>`:''}<p>نام دانشجو:<br><b>مهرشاد حسینی</b></p><p class="supervisor">استاد راهنما:<br>دکتر علائیان</p><p class="date">آذر ۱۴۰۵</p></section>`;}
function graph(){let svg='<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 600 210">';let x=[65,220,380,535],ys=[[75,135],[45,105,165],[45,105,165],[75,135]];
 for(let a=0;a<2;a++)for(let b=0;b<3;b++)svg+=`<line x1="65" y1="${ys[0][a]}" x2="220" y2="${ys[1][b]}" stroke="#aaa"/>`;
 for(let a=0;a<3;a++)for(let b=0;b<2;b++)svg+=`<line x1="380" y1="${ys[2][a]}" x2="535" y2="${ys[3][b]}" stroke="#aaa"/>`;
 for(let a=0;a<3;a++)svg+=`<line x1="220" y1="${ys[1][a]}" x2="380" y2="${ys[2][a]}" stroke="black" stroke-width="2"/>`;
 for(let j=0;j<4;j++){svg+=`<text x="${x[j]}" y="20" text-anchor="middle" font-family="Georgia" font-size="18">${'ABCD'[j]}</text>`;for(let i=0;i<ys[j].length;i++)svg+=`<circle cx="${x[j]}" cy="${ys[j][i]}" r="6" fill="white" stroke="black"/>`;}
 return svg+'</svg>';}
let main=cover('برچسب‌گذاری ۳ کوردیال جمعی گراف علا','درجهٔ هفت در اندازه‌های کوچک و بزرگ');
main+='<section class="sheet toc"><h1>فهرست مطالب</h1>';
for(const line of ['فصل اول: مفاهیم و تعریف مسئله','فصل دوم: هستهٔ تطابق، درجهٔ یک','فصل سوم: هسته‌های دوری با اندازهٔ بخش‌پذیر بر سه','فصل چهارم: درجهٔ دو و هسته‌های نزدیک کامل','فصل پنجم: فرمول شرط‌دار برای هر درجه','فصل ششم: خانواده‌های دیگر و گواه‌های جامع','فصل هفتم: درجهٔ سه برای همهٔ اندازه‌ها','فصل هشتم: درجهٔ n−3 برای همهٔ اندازه‌ها','فصل نهم: درجهٔ دلخواه؛ قاعدهٔ مشترک و مرز نتیجه','فصل دهم: درجهٔ چهار؛ ساختِ شرط‌دار','فصل یازدهم: الگوریتم‌ها و معنای کامل بودن','فصل دوازدهم: انتقالِ اثبات با تقارن و بلوک','فصل سیزدهم: فرمول بلوکیِ درجه‌های باقی‌مانده','فصل چهاردهم: هر هسته و هر درجه با بیرونیِ کافی','فصل پانزدهم: گواهِ نه پایه و هدفِ باقی‌مانده','فصل شانزدهم: تمام درجه‌ها برای هسته‌های گردشی','فصل هفدهم: ترمیمِ دوره‌ایِ یک خانوادهٔ درجهٔ چهار','فصل هجدهم: سه‌تایی‌ها بدونِ فرضِ تقارن','فصل نوزدهم: بستنِ دورها با یک تعویض','فصل بیستم: دورهای هم‌علامت با هر طول','فصل بیست و یکم: درجهٔ چهار و مکمل آن','فصل بیست و دوم: درجهٔ پنج و مکمل آن','فصل بیست و سوم: درجهٔ شش و مکمل آن','فصل بیست و چهارم: اصلاح خطا با چند وزن','فصل بیست و پنجم: درجهٔ هفت و مکمل آن'])main+=`<p>${line}</p>`;
main+='<h2>شیوهٔ مطالعه</h2><p>روش لیبل‌گذاری در متن اصلی و اثبات‌های فنی، جدول‌ها و گزارش کنترل در پیوست مستقل‌اند. درجه‌های حل‌شده با درجه‌های شرط‌دار یا حل‌نشده اشتباه گرفته نمی‌شوند. همهٔ گزارش‌ها با قانون جمع پیمانهٔ سه نوشته شده‌اند.</p></section>';
let mainText=read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/06_reports/seven/source/project_complete.md').replaceAll('پیوست ح','پیوست ت');
for(const part of mainText.split('<!-- PAGE -->'))main+=`<section class="sheet${part.includes("نقشهٔ نتیجه‌ها")?" resultmap":""}">${md(part).replace('<p>{{GRAPH}}</p>',`<figure>${graph()}<div class="caption">چهار لایهٔ گراف علا؛ هسته بین دو بخش میانی قرار دارد.</div></figure>`)}</section>`;
let app=cover('پیوست اثبات‌ها و گواه‌های گراف علا','همراه ویرایش یکپارچهٔ پروژه');
function appendDoc(title,body){let first=true;for(let part of body.replace(/^# [^\n]+\n/,'').split('<!-- PAGE -->')){app+=`<section class="appendix">${first?`<h1>${title}</h1>`:''}${md(part)}</section>`;first=false;}}
let tails=JSON.parse(read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'));let table='| $r$ | $s$ | $\\ell$ | $X$ | $Y$ | $Z$ | $W$ | $V_{res}$ | $E_{res}$ |\n|---|---|---|---|---|---|---|---|---|\n';
for(const t of tails)table+=`|${t.r}|${t.s}|${t.l}|${t.A||'-'}|${t.B||'-'}|${t.C||'-'}|${t.D||'-'}|$(${t.V})$|$(${t.E})$|\n`;
appendDoc('پیوست الف: رشته‌های کوتاهِ درجهٔ یک','برای فرمول فصل دوم، سه باقی‌مانده را انتخاب کنید. رشته‌ها از چپ به راست‌اند و خط تیره یعنی رشتهٔ خالی.\n\n'+table);
appendDoc('پیوست الف، ادامه: اثبات درجهٔ یک',read(pdfRoot+'/03_matching.md')+'\n\n'+read(proofRoot+'/residue_table.md'));
appendDoc('پیوست ب: درجهٔ دو و هسته‌های نزدیک کامل',read(proofRoot+'/PROOF_t2_dense_fa.md'));
appendDoc('پیوست پ: معیار عمومیِ تکمیل هسته',read(proofRoot+'/PROOF_core_reduction_fa.md'));
appendDoc('پیوست ت: فرمول‌های شرط‌دار برای هر درجه',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261209/PROOF_universal_outer_fa.md'));
appendDoc('پیوست ث: گواه جامعِ تمام درجه‌ها تا اندازهٔ ده',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261209/PROOF_n10_complete_fa.md'));
appendDoc('پیوست ج: برهان کلیِ درجهٔ سه برای همهٔ اندازه‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'));
appendDoc('پیوست چ: درجهٔ n−3 و جدول‌های مکمل',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261214_project/PROOF_n_minus_3_fa.md'));
appendDoc('پیوست ح: گزارش بازبینی پژوهش',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261214_project/audit_appendix_fa.md'));
appendDoc('پیوست خ: برهان ساختِ شرط‌دارِ درجهٔ چهار',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261215_t4_algorithms/PROOF_t4_profiles_fa.md'));
appendDoc('پیوست د: ثبت الگوریتم‌ها و برهان درستی',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261215_t4_algorithms/ALGORITHMS_fa.md'));
appendDoc('پیوست ذ: انتقالِ اثبات، صفحه‌های تصویری و بلوک‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261215_general_degree/PROOF_orbit_blocks_fa.md'));
appendDoc('پیوست ر: فرمول عمومیِ محله‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261215_general_degree/PROOF_general_profiles_fa.md'));
appendDoc('پیوست ز: گواه‌های کوچکِ بخش ثابت',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261215_general_degree/small_fixed_table_fa.md'));
appendDoc('پیوست ژ: زمینه و گزارش بررسی',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261215_general_degree/literature_notes_fa.md')+'\n\n<!-- PAGE -->\n\n'+read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261215_general_degree/validation_notes_fa.md'));
appendDoc('پیوست س: قضیهٔ عمومی برای هستهٔ دلخواه',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261216_unrestricted_outer/PROOF_unrestricted_outer_fa.md'));
appendDoc('پیوست ش: نه پایه و تصمیم‌گیریِ کامل',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261216_unrestricted_outer/PROOF_nine_bases_fa.md'));
appendDoc('پیوست ص: گزارش کنترلِ مرحلهٔ تازه',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261216_unrestricted_outer/validation_notes_fa.md'));
appendDoc('پیوست ض: تمام اندازه‌ها و درجه‌های هستهٔ گردشی',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261216_small_bases/PROOF_circulant_all_n_fa.md'));
appendDoc('پیوست ط: مانعِ انتخاب ثابت و ترمیمِ دوره‌ای',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261216_small_bases/PROOF_periodic_repair_fa.md'));
appendDoc('پیوست ظ: کنترلِ اثبات‌های تازه',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261216_small_bases/validation_notes_fa.md'));
appendDoc('پیوست ع: سه‌تایی‌های نامتقارن و جنگلِ بلوک‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261216_twisted_blocks/PROOF_twisted_blocks_fa.md'));
appendDoc('پیوست غ: گزارش کنترلِ بلوک‌های نامتقارن',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261216_twisted_blocks/validation_notes_fa.md'));
appendDoc('پیوست ف: دورهای سازگار و مرزِ روشِ فازها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_20261218_cycle_blocks/PROOF_cycle_blocks_fa.md'));
appendDoc('پیوست ق: گزارش کنترلِ دورهای سازگار',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_20261218_cycle_blocks/validation_notes_fa.md'));
appendDoc('پیوست ک: دورهای هم‌علامت با طولِ دلخواه و جهتِ رشته‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/continuation_cycle_lengths/PROOF_arbitrary_lengths_fa.md'));
appendDoc('پیوست گ: کنترلِ تمام طول‌های زوج و جهت‌ها',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/07_notes/continuation_cycle_lengths/validation_notes_fa.md'));
appendDoc('پیوست ل: شش ستون برای درجهٔ چهار و تعمیم آن',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/quintic/PROOF21_corrected.md'));
appendDoc('پیوست م: درجهٔ پنج و مکمل آن',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/quintic/PROOF5_fa.md'));
appendDoc('پیوست ن: درجهٔ شش و مکمل آن',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/sextic/PROOF6_fa.md'));
appendDoc('پیوست و: کران عمومی با چند وزن',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/sextic/PROOF_weights_fa.md'));
appendDoc('پیوست ه: درجهٔ هفت و مکمل آن در دو دامنه',read('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/seven/PROOF7_fa.md'));
const browser=await chromium.launch({headless:true,executablePath:'C:/Program Files/Google/Chrome/Application/chrome.exe',args:['--allow-file-access-from-files']});
let result=[];
for(const [name,body]of [['project_seven',main],['appendix_seven',app]]){
 const html=`<!doctype html><html lang="fa" dir="rtl"><head><meta charset="utf-8"><title>${name} - مهرشاد حسینی</title><style>${cssKatex}\n${css}\nbody{width:164mm}a{overflow-wrap:anywhere}.appendix{font-size:10.1pt;line-height:1.75}.appendix .equation{font-size:10.1pt}.appendix table{font-size:8pt;line-height:1.4}</style></head><body>${body}</body></html>`;
 const page=await browser.newPage({viewport:{width:1100,height:1400}});await page.setContent(html,{waitUntil:'load'});await page.evaluate(()=>document.fonts.ready);await page.emulateMedia({media:'print'});
 await page.evaluate(()=>{
  for(const cell of document.querySelectorAll('td,th'))cell.dir=/[\u0600-\u06ff]/.test(cell.textContent)?'rtl':'ltr';
  const walk=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT),nodes=[];
  while(walk.nextNode()){const n=walk.currentNode;if(n.parentElement.closest('.katex,pre,code,svg,style,script,.equation'))continue;if(/[\u0600-\u06ff]/.test(n.textContent)&&/[A-Za-z0-9]/.test(n.textContent))nodes.push(n);}
  for(const n of nodes){let s=n.textContent,last=0,frag=document.createDocumentFragment();for(const m of s.matchAll(/[A-Za-z0-9_(),.=+\-/%]+(?:[ \t]+[A-Za-z0-9_(),.=+\-/%]+)*/g)){frag.append(s.slice(last,m.index));const b=document.createElement('bdi');b.dir='ltr';b.textContent=m[0];frag.append(b);last=m.index+m[0].length;}frag.append(s.slice(last));n.replaceWith(frag);}
  const max=164/25.4*96;for(const e of document.querySelectorAll('.equation')){const width=Math.max(0,...[...e.querySelectorAll('.base')].map(k=>k.getBoundingClientRect().width));if(width>max)e.style.fontSize=(parseFloat(getComputedStyle(e).fontSize)*max/width*.98)+'px';}
 });
 const overflow=await page.evaluate(()=>[...document.querySelectorAll('.equation .base,table,pre')].map(e=>({width:e.getBoundingClientRect().width,text:e.textContent.slice(0,80)})).filter(x=>x.width>164/25.4*96+3));
 if(overflow.length)throw Error(JSON.stringify(overflow));
 fs.writeFileSync(src+'/'+name+'.html',await page.content());
 await page.pdf({path:out+'/'+name+'.pdf',preferCSSPageSize:true,printBackground:true,displayHeaderFooter:true,headerTemplate:'<div></div>',footerTemplate:'<div style="font-family:Tahoma;font-size:9px;text-align:center;width:100%"><span class="pageNumber"></span></div>',tagged:true,outline:true});
 result.push({name,overflow});await page.close();
}
await browser.close();fs.writeFileSync(src+'/build_result.json',JSON.stringify({mathCount,result},null,2));console.log(JSON.stringify({mathCount,result}));
