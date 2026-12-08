import fs from 'node:fs';
import path from 'node:path';
import {createRequire} from 'node:module';
import {fileURLToPath,pathToFileURL} from 'node:url';
const here=path.dirname(fileURLToPath(import.meta.url));
const root=path.resolve(here,'../../01_proofs');
const deps=process.env.CODEX_NODE_MODULES || 'C:/Program Files/WindowsApps/OpenAI.CodexPrimaryRuntime.v26-1207-868-0_26.1207.868.0_x64__3k8sg7r9htsxt/dependencies/node/node_modules';
const {marked}=await import(pathToFileURL(path.join(deps,'marked/lib/marked.esm.js')).href);
const {chromium}=await import(pathToFileURL(path.join(deps,'playwright/index.mjs')).href);
const req=createRequire(import.meta.url);
const katex=req(path.join(here,'vendor/package/dist/katex.js'));
const read=(p)=>fs.readFileSync(p,'utf8').replace(/^\uFEFF/,'');
const esc=(s)=>s.replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;');
const refs={'PROOF_t1_fa.md':'فصل ۳','PROOF_t2_dense_fa.md':'فصل ۴','PROOF_middle_progress_fa.md':'فصل ۵','PROOF_core_reduction_fa.md':'فصل ۶','PROOF_fixed_B_obstruction_fa.md':'فصل ۷'};
let mathCount=0; const errors=[];
function math(tex,display){tex=tex.replaceAll(String.raw`\text{ یا }`,String.raw`\text{ or }`).replaceAll(String.raw`\text{ در }`,String.raw`\text{ when }`).replaceAll(String.raw`\text{ برای }`,String.raw`\text{ for }`);mathCount++;try{return katex.renderToString(tex.trim(),{displayMode:display,throwOnError:true,strict:'ignore',output:'html',trust:false});}catch(e){errors.push({tex,error:e.message});return `<span class="math-error">${esc(tex)}</span>`;}}
function md(s){
 const replacements=[
 ['m̄=1+((m−1) mod3)',String.raw`$\bar m=1+((m-1)\bmod3)$`],
 ['k̄=1+((k−1) mod3)',String.raw`$\bar k=1+((k-1)\bmod3)$`],
 ['|a|=m̄',String.raw`$|a|=\bar m$`],['|d|=k̄',String.raw`$|d|=\bar k$`],
 ['m̄,k̄',String.raw`$\bar m,\bar k$`],['m̄',String.raw`$\bar m$`],['k̄',String.raw`$\bar k$`],
 ['β=pU+εe_b',String.raw`$\beta=pU+\varepsilon e_b$`],
 ['γ=pU+εe_c',String.raw`$\gamma=pU+\varepsilon e_c$`],
 ['r=m mod3',String.raw`$r=m\bmod3$`],['s=n mod3',String.raw`$s=n\bmod3$`],['ℓ=k mod3',String.raw`$\ell=k\bmod3$`]
 ];for(const[a,b]of replacements)s=s.replaceAll(a,b);
 s=s.replace(/[\u2010-\u2015]/g,'-');for(const [a,b]of Object.entries(refs))s=s.replaceAll(a,b);let tokens=[];
 s=s.replace(/\\\[([\s\S]*?)\\\]/g,(_,tex)=>{let id=tokens.length;tokens.push(`<div class="equation">${math(tex,true)}</div>`);return `\n\nMATHBLOCK${id}TOKEN\n\n`;});
 s=s.replace(/\\\(([\s\S]*?)\\\)/g,(_,tex)=>{let id=tokens.length;tokens.push(`<span class="inline-math" dir="ltr">${math(tex,false)}</span>`);return `MATHINLINE${id}TOKEN`;});
 s=s.replace(/\$([^$\n]+?)\$/g,(_,tex)=>{let id=tokens.length;tokens.push(`<span class="inline-math" dir="ltr">${math(tex,false)}</span>`);return `MATHINLINE${id}TOKEN`;});
 let html=marked.parse(s,{gfm:true,breaks:false});html=html.replace(/<p>MATHBLOCK(\d+)TOKEN<\/p>/g,(_,id)=>tokens[+id]);html=html.replace(/MATH(?:INLINE|BLOCK)(\d+)TOKEN/g,(_,id)=>tokens[+id]);return html;}
function stripTitle(s){return s.replace(/^# [^\n]+\n/,'').replace(/^تاریخ:[^\n]+\n/m,'');}
function source(name){return stripTitle(read(path.join(root,name)));}
function figure(){const X=[82,256,430,604],ys=[[116,228],[76,172,268],[76,172,268],[116,228]];let svg='<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 690 350" role="img" aria-label="Four independent layers of an Ala graph">';
 for(let i=0;i<4;i++)svg+=`<rect x="${X[i]-53}" y="18" width="106" height="282" rx="14" fill="${i%2===0?'#eef7f3':'#f4f1fb'}" stroke="#d7e1e7"/><text x="${X[i]}" y="47" text-anchor="middle" font-family="Georgia" font-size="23" fill="#173955">${'ABCD'[i]}</text>`;
 const edge=(a,ia,b,ib,core=false)=>`<line x1="${X[a]}" y1="${ys[a][ia]}" x2="${X[b]}" y2="${ys[b][ib]}" stroke="${core?'#c88623':'#9ab1c3'}" stroke-width="${core?3:1.5}" opacity="${core?1:.8}"/>`;
 for(let i=0;i<2;i++)for(let j=0;j<3;j++)svg+=edge(0,i,1,j);for(let i=0;i<3;i++)for(let j=0;j<2;j++)svg+=edge(2,i,3,j);for(let i=0;i<3;i++)svg+=edge(1,i,2,i,true);
 for(let i=0;i<4;i++)for(let j=0;j<ys[i].length;j++){svg+=`<circle cx="${X[i]}" cy="${ys[i][j]}" r="10" fill="${i%2===0?'#28715c':'#7552a7'}" stroke="white" stroke-width="2"/><text x="${X[i]+16}" y="${ys[i][j]+5}" font-family="Tahoma" font-size="13" fill="#35424d">${'abcd'[i]}${j+1}</text>`;}
 for(let i=0;i<4;i++)svg+=`<text x="${X[i]}" y="323" text-anchor="middle" font-family="Tahoma" font-size="13" fill="#445868">${['m = 2','n = 3','n = 3','k = 2'][i]}</text>`;
 svg+='</svg>';return `<figure>${svg}<figcaption>شکل ۱. بلوک‌های بیرونی کامل‌اند و خطوط میانی طلایی، تطابقِ نمونه را نشان می‌دهند. سبز و بنفش فقط دو بخش ساختاریِ گراف را مشخص می‌کنند و برچسب‌های ۰،۱،۲ نیستند.</figcaption></figure>`;}
const chapters=[];
const add=(title,body)=>chapters.push({title,body});
add('اعلاگراف: تعریف، ساختار و خواص پایه',stripTitle(read(path.join(here,'01_graph.md'))));
add('تعریف جمعی و مدل دقیق شمارش',stripTitle(read(path.join(here,'02_definitions.md'))));
add('اثبات کامل برای هستهٔ تطابق',stripTitle(read(path.join(here,'03_matching.md'))));
let fam=source('PROOF_t2_dense_fa.md').split('## ۱۰. مرز نتیجه و ارزیابی مستقل')[0];
add('هسته‌های ۲-منتظم و هسته‌های نزدیک به کامل',fam);
let middle=source('PROOF_middle_progress_fa.md').split('## ۸. آنچه هنوز لازم است')[0];
add('هستهٔ عمومی، متمم، ترکیب و گواه‌های کامل',middle);
let reduction=source('PROOF_core_reduction_fa.md').split('## ۶. پیاده‌سازی و شاهدها')[0];
add('فروکاست دقیق تمام درجه‌ها به لم هسته',reduction);
add('مثال نقضِ یک مسیر کمکی و برهان ناممکن بودن آن',source('PROOF_fixed_B_obstruction_fa.md'));
add('راهنمای بازتولید، دامنهٔ نتیجه و منابع',stripTitle(read(path.join(here,'08_endmatter.md'))));
let appendices=[];
appendices.push({title:'پیوست A - گواه‌های ۲۷گانهٔ هستهٔ تطابق',caption:'اندازه‌ها در این جدول باقی‌مانده‌های صفر، یک و دو هستند. Q با عنوان P در جدول آمده و سطرهای ماتریس با ; جدا شده‌اند. تعریف همهٔ ستون‌ها در فصل ۳ آمده است.',body:read(path.join(root,'residue_table.md'))});
const famTables=read(path.join(root,'families_tables.md')).split(/\n## Family /).filter(s=>s.trim());
const fNames=['هستهٔ کامل، t=n','متمم تطابق، t=n-1','هستهٔ ۲-منتظم، t=2','متمم هستهٔ ۲-منتظم، t=n-2'];
for(let i=0;i<famTables.length;i++){let part=famTables[i].replace(/^\d+\s*\n/,'');appendices.push({title:`پیوست B-${i+1} - ${fNames[i]}`,caption:`Family ${i}. در خانواده‌های ۰ و ۱، ستون ششم ماتریس Q است؛ در خانواده‌های ۲ و ۳، (b,c,alt) است. تعریف باقیمانده‌ها، اندازهٔ پایه و دو ستون شمارشی در فصل ۴ آمده است.`,body:part});}
appendices.push({title:'پیوست C-1 - تکمیل خود هستهٔ دارای S',caption:'برای فصل ۵. r و l باقی‌ماندهٔ اندازه‌های بیرونی و s باقی‌ماندهٔ n هستند. در r=0 یا l=0، اندازهٔ پایهٔ آن بخش ۳ است.',body:read(path.join(root,'balanced_core_completion_table.md'))});
appendices.push({title:'پیوست C-2 - تکمیل متممِ هستهٔ دارای S',caption:'برای فصل ۵. ستون‌های پایانی از فرمول‌های تکمیل متمم به دست آمده‌اند؛ اعداد منفی، انحراف از جملهٔ یکنواخت‌اند و شمارش واقعی منفی نیست.',body:read(path.join(root,'balanced_core_complement_table.md'))});
const rTables=read(path.join(root,'core_package_completion_tables.md')).split(/\n## t mod 3 = /).filter(s=>s.trim());
for(let i=0;i<rTables.length;i++){let part=rTables[i].replace(/^\d+\s*\n/,'');appendices.push({title:`پیوست D-${i+1} - معیار عمومی، t mod 3 = ${i}`,caption:'برای فصل ۶. ستون b,c,r_E مقدار r_E=nt mod3 را نشان می‌دهد؛ بردار هسته K U + r_E e_(b+c) است. هر دو ستون پایانی در تمام سطرها متعادل‌اند.',body:part});}
const toc=chapters.map((c,i)=>`<a href="#ch${i+1}"><span>${i+1}</span>${c.title}</a>`).join('')+`<a href="#appendix"><span>پ</span>پیوست‌های کامل جدول‌ها: ۱۰ جدول، ۲۷۰ سطر</a>`;
const scope=`<table class="scope"><thead><tr><th>دامنه</th><th>وضعیت و نوع اثبات</th></tr></thead><tbody><tr><td>همهٔ اندازه‌ها؛ <bdi dir="ltr">t=1,2,n-2,n-1,n</bdi></td><td>اثبات سازندهٔ تحلیلی برای هر هسته</td></tr><tr><td>همهٔ هسته‌ها و درجه‌ها تا <bdi dir="ltr">n=9</bdi></td><td>گواه‌های متناهی کامل + بالابریِ m,k</td></tr><tr><td><bdi dir="ltr">n=10</bdi> و <bdi dir="ltr">t=3,7</bdi></td><td>شمارش کامل کلاس‌ها و گواه‌های مستقل</td></tr><tr><td>خانواده‌های ترکیبی، تقارنی و محلی</td><td>قضیه‌های نامتناهی با فرض صریح</td></tr><tr><td>تمام هسته‌ها با n نامحدود و همهٔ درجه‌های میانی</td><td>در این پرونده هنوز اثبات نشده است</td></tr></tbody></table>`;
const css=`@page{size:A4;margin:22mm 19mm 20mm}*{box-sizing:border-box}html{direction:rtl}body{width:172mm;margin:0;color:#1c2833;font-family:Tahoma,Arial,sans-serif;font-size:10.7pt;line-height:1.70;-webkit-print-color-adjust:exact;print-color-adjust:exact}h1,h2,h3{color:#183e57;line-height:1.55;break-after:avoid;page-break-after:avoid}h1{font-size:20pt;margin:0 0 9mm}h2{font-size:13.8pt;margin:8mm 0 3mm;border-bottom:1px solid #d9e4eb;padding-bottom:2mm}h3{font-size:12pt;margin:5mm 0 2mm}p{margin:0 0 3.3mm;orphans:3;widows:3;text-align:justify}strong{color:#183e57}a{color:#21677f;text-decoration:none}code{font-family:Consolas,'Courier New',monospace;font-size:.88em;direction:ltr;unicode-bidi:isolate;overflow-wrap:anywhere}pre{font-family:Consolas,'Courier New',monospace;font-size:8.7pt;line-height:1.5;direction:ltr;unicode-bidi:isolate;text-align:left;white-space:pre-wrap;overflow-wrap:anywhere;background:#f2f6f8;border:1px solid #d9e4eb;border-radius:4px;padding:3mm;break-inside:avoid}pre code{font-size:inherit}blockquote{background:#eff5f7;border-right:3px solid #2c7886;margin:4mm 0;padding:3mm 4mm;break-inside:avoid}ul,ol{margin:0 0 4mm;padding-right:6mm}li{margin-bottom:2mm;orphans:2;widows:2}table{break-inside:avoid;page-break-inside:avoid;border-collapse:collapse;width:100%;direction:ltr;font-size:9pt;line-height:1.6;margin:4mm 0 6mm}thead{display:table-header-group}tr{break-inside:avoid}th{background:#e9f0f5;color:#173e56;font-weight:bold}td,th{border:1px solid #ccd9e2;padding:2mm;text-align:center;vertical-align:middle;overflow-wrap:anywhere}td[dir=rtl],th[dir=rtl]{font-family:Tahoma,Arial,sans-serif}.chapter{break-before:page;page-break-before:always}.chapter:first-of-type{break-before:auto}#ch3{font-size:10.4pt;line-height:1.65}#ch3 h2{margin-top:6mm}#ch3 p{margin-bottom:2.8mm}#ch3 .equation{margin:2.5mm 0}.eyebrow{font-size:9pt;letter-spacing:.2px;color:#44808a;margin-bottom:3mm}.chapter-number{display:block;color:#6a919c;font-size:10pt;margin-bottom:2mm}.equation{direction:ltr;text-align:center;margin:3.5mm 0;break-inside:avoid;page-break-inside:avoid;line-height:1.35;font-size:10.9pt;padding:1mm 0}.katex-display{margin:.4em 0}.katex{font-size:1.08em}.inline-math{display:inline-block;direction:ltr;unicode-bidi:isolate;max-width:100%;vertical-align:baseline}.inline-math .katex{font-size:1.03em}.equation .katex{white-space:nowrap}.math-error{color:red;border:2px solid red}figure{margin:5mm 0 6mm;break-inside:avoid}figure svg{width:100%;display:block}figcaption{font-size:8.7pt;color:#526775;line-height:1.7;text-align:justify}.cover{height:248mm;position:relative;break-after:page;padding:8mm 0 0;display:block}.cover .topline{font-size:10pt;color:#527b8c;border-top:4px solid #216879;padding-top:5mm}.cover h1{font-size:28pt;line-height:1.55;border:0;margin:7mm 0 3mm}.cover .subtitle{font-size:14pt;color:#4a697a;line-height:2}.cover .cover-note{position:absolute;bottom:4mm;left:0;right:0;font-size:9.5pt;line-height:1.9;border-top:1px solid #d5e2e8;padding-top:5mm;color:#4b6474}.cover .hero-math{direction:ltr;unicode-bidi:isolate;text-align:center;font-size:16pt;color:#1a6074;background:#edf4f6;border-right:4px solid #c78b37;padding:5mm 2mm;margin:5mm 0}.cover figure{width:94%;margin:3mm auto}.cover figure svg{max-height:75mm}.cover figcaption{font-size:8pt;line-height:1.6}.guide{break-after:page;font-size:10pt;line-height:1.65}.guide h1{font-size:21pt}.toc{display:grid;grid-template-columns:1fr;gap:1.4mm;margin:4mm 0}.toc a{display:flex;gap:3mm;align-items:center;padding:1.5mm 0;border-bottom:1px solid #e0e8ed;font-size:10.6pt}.toc span{font-family:Tahoma;color:#a47429;min-width:6mm}.scope{direction:rtl;font-size:8.7pt}.scope td{text-align:right}.guide .note{background:#f7f3e9;border-right:3px solid #bd913f;padding:3mm 4mm;font-size:9.6pt;line-height:1.85}.appendix-page{break-before:page;page-break-before:always}.appendix-page h1{font-size:18pt;margin-bottom:4mm}.appendix-page .caption{font-size:9pt;color:#526a78;margin-bottom:5mm}.appendix-page table{font-family:Consolas,'Courier New',monospace;font-size:8.7pt;line-height:1.45;margin:3mm 0}.appendix-page td,.appendix-page th{padding:1.4mm .9mm;white-space:nowrap;overflow-wrap:normal}.appendix-page th{font-family:Tahoma,sans-serif;font-size:8.2pt}.appendix-page tbody tr:nth-child(3n+1){background:#f6f8fa}.appendix-page td:nth-child(-n+3){color:#557385;font-weight:bold}#ch8{font-size:10.4pt;line-height:1.65}#ch8 h2{margin-top:6mm}#ch8 table{font-size:8.3pt;line-height:1.35}#ch8 td,#ch8 th{padding:1.1mm 1.5mm}.reference p{text-align:left;direction:ltr;line-height:1.6;font-family:Tahoma,Arial,sans-serif;font-size:9.5pt}.source-note{font-size:8.7pt;color:#6a7b85;margin-bottom:5mm}.scope-banner{background:#eff5f7;padding:3.5mm 4mm;border-right:3px solid #2c7886;margin-bottom:6mm;font-size:9.8pt}.latin-run{direction:ltr;unicode-bidi:isolate} .tag{color:#536d7a}`;
let html=`<!doctype html><html lang="fa" dir="rtl"><head><meta charset="utf-8"><title>اعلاگراف و ۳-کوردیال جمعی | تعریف، خواص و اثبات‌ها</title><link rel="stylesheet" href="vendor/package/dist/katex.min.css"><style>${css}</style></head><body>`;
html+=`<section class="cover"><div><div class="topline">گزارش یکپارچهٔ پژوهشی • پروژهٔ 3cordial</div><h1>اعلاگراف<br>و ۳-کوردیال جمعی</h1><div class="subtitle">تعریف و خواص ساختاری<br>قضایا، شرایط و اثبات‌های سازندهٔ کامل</div><div class="hero-math">${math('f^{+}(uv)=(f(u)+f(v))\\bmod3',true)}</div>${figure()}</div><div class="cover-note">بر پایهٔ <bdi dir="ltr">PROOF_general_fa.md</bdi> و نتایج تکمیلی همین پرونده<br>شامل جدول‌های کامل گواه، نمونه‌ها و راهنمای بازتولید<br>نسخهٔ ۱۵ نوامبر ۲۰۲۶</div></section>`;
html+=`<section class="guide"><div class="eyebrow">راهنمای خواندن</div><h1>دامنهٔ گزارش و فهرست مطالب</h1><p>این گزارش تعریف اعلاگراف را از ابتدا توضیح می‌دهد و اثبات‌های پراکندهٔ پرونده را در یک متن مستقل جمع می‌کند. تمام برچسب‌گذاری‌های اصلی با جمع پیمانهٔ ۳ هستند؛ تعریف قدرمطلق تفاضل فقط برای رفع ابهام معرفی می‌شود.</p>${scope}<div class="note">حکمِ همهٔ هسته‌های دلخواه با اندازهٔ نامحدود و تمام درجه‌های میانی، در این پرونده هنوز اثبات نشده است. فصل ۶ فروکاست دقیق آن به لم هسته را توضیح می‌دهد. اثبات‌های مشروط با اثبات‌های بی‌قید و گواه‌های متناهی جدا مشخص شده‌اند.</div><nav class="toc">${toc}</nav><p class="source-note">شماره‌گذاری فرمول‌ها و بخش‌های درون هر فصل مستقل است. عبارت «هر هسته» به همهٔ آرایش‌های سادهٔ دوبخشی با همان اندازه و درجه اشاره دارد. فهرست بالا در PDF قابل کلیک است.</p></section>`;
let combined='';
for(let i=0;i<chapters.length;i++){let c=chapters[i];combined+=`\n\n# فصل ${i+1}: ${c.title}\n\n${c.body}\n`;let body=md(c.body).replace('<p>{{GRAPH_FIGURE}}</p>',figure()).replace('{{GRAPH_FIGURE}}',figure());html+=`<section class="chapter" id="ch${i+1}"><span class="chapter-number">فصل ${i+1}</span><h1>${c.title}</h1>${body}</section>`;}
for(let i=0;i<appendices.length;i++){let a=appendices[i];combined+=`\n\n# ${a.title}\n\n${a.caption}\n\n${a.body}`;html+=`<section class="appendix-page" id="${i===0?'appendix':`app${i}`}"><h1>${a.title}</h1><p class="caption">${a.caption}</p>${md(a.body)}</section>`;}
html+='</body></html>';
if(errors.length){fs.writeFileSync(path.join(here,'qa/math_errors.json'),JSON.stringify(errors,null,2));throw new Error(`KaTeX errors ${errors.length}`);}
fs.writeFileSync(path.join(here,'qa/math_errors.json'),'[]');
fs.writeFileSync(path.join(here,'report_complete.md'),combined);
fs.writeFileSync(path.join(here,'PROOF_general_fa.html'),html);
const browser=await chromium.launch({headless:true,executablePath:'C:/Program Files/Google/Chrome/Application/chrome.exe',args:['--no-sandbox','--allow-file-access-from-files']});
const page=await browser.newPage({viewport:{width:1000,height:1300},deviceScaleFactor:1});
await page.goto(pathToFileURL(path.join(here,'PROOF_general_fa.html')).href,{waitUntil:'networkidle'});
await page.evaluate(async()=>{await document.fonts.ready;for(const cell of document.querySelectorAll('td,th'))cell.setAttribute('dir',/[\u0600-\u06ff]/.test(cell.textContent)?'rtl':'ltr');});
// Isolate plain Latin/Greek variable runs in Persian prose. Formula and code DOM is untouched.
await page.evaluate(()=>{let walker=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT);let nodes=[];while(walker.nextNode()){let n=walker.currentNode;if(n.parentElement.closest('.katex,code,pre,svg,table,.equation,.cover,.toc'))continue;if(/[\u0600-\u06ff]/.test(n.textContent)&&/[A-Za-z\u03b1-\u03c9]/.test(n.textContent))nodes.push(n);}for(let n of nodes){let s=n.textContent,regex=/[A-Za-z\u03b1-\u03c90-9_²³⁺*≤≥=−+\-(),.|:%↦\[\]{}\/∈∪×ΣΠ∑≡→^]+(?:[ \t]+[A-Za-z\u03b1-\u03c90-9_²³⁺*≤≥=−+\-(),.|:%↦\[\]{}\/∈∪×ΣΠ∑≡→^]+)*/g,last=0,frag=document.createDocumentFragment();for(let m of s.matchAll(regex)){frag.append(s.slice(last,m.index));let b=document.createElement('bdi');b.dir='ltr';b.textContent=m[0];frag.append(b);last=m.index+m[0].length;}frag.append(s.slice(last));n.replaceWith(frag);}});
await page.emulateMedia({media:'print'});
const fits=await page.evaluate(()=>{let changes=[];let available=172/25.4*96;for(let el of document.querySelectorAll('.equation')){let k=el.querySelector('.katex');if(!k)continue;let width=Math.max(0,...[...el.querySelectorAll(".base")].map(x=>x.getBoundingClientRect().width));if(width>available){let old=parseFloat(getComputedStyle(el).fontSize),size=old*available/width*.97;el.style.fontSize=size+'px';changes.push({width,old,size});}}return changes;});
const overflows=await page.evaluate(()=>{let max=172/25.4*96;return [...document.querySelectorAll('.equation .base,.appendix-page table,pre')].map(e=>({type:e.tagName,width:e.getBoundingClientRect().width,text:e.textContent.slice(0,100)})).filter(e=>e.width>max+5);});
// Persist the final DOM with bidi isolation and fit adjustments for exact reproduction.
fs.writeFileSync(path.join(here,'PROOF_general_fa.html'),await page.content());
const footer=`<div style="width:100%;font-family:Tahoma,sans-serif;font-size:8px;color:#607684;border-top:1px solid #d8e2e8;padding-top:5px;margin:0 72px;display:flex;justify-content:space-between;direction:rtl"><span>اعلاگراف و ۳-کوردیال جمعی</span><span>صفحهٔ <span class="pageNumber"></span> از <span class="totalPages"></span></span></div>`;
await page.pdf({path:path.join(path.dirname(here),'PROOF_general_fa.pdf'),format:'A4',preferCSSPageSize:true,printBackground:true,displayHeaderFooter:true,headerTemplate:'<div></div>',footerTemplate:footer,tagged:true,outline:true});
fs.writeFileSync(path.join(here,'qa/build_manifest.json'),JSON.stringify({mathCount,chapters:chapters.length,appendixTables:appendices.length,tableRows:appendices.length*27,formulaFits:fits,overflowChecks:overflows,output:path.join(path.dirname(here),'PROOF_general_fa.pdf')},null,2));
await browser.close();
console.log(JSON.stringify({mathCount,chapters:chapters.length,appendixTables:appendices.length,overflows:overflows.length,formulaFits:fits.length,pdf:path.join(path.dirname(here),'PROOF_general_fa.pdf')}));






