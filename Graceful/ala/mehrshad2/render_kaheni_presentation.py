"""Render the Persian presentation handout with PyMuPDF and Windows Tahoma."""

import re
from pathlib import Path
import fitz
from kaheni_blowup import construct as blowup
from kaheni_odd_blocks import construct as odd_blocks
from kaheni_paired_outer import construct as paired
from circulant_6_3_even_outer import construct as circ
from circulant_6_3_fixed_outer import construct as fixed
from circulant_8_4_outer import construct as circ8
from draw_kaheni_examples import draw_examples, worked_examples, OUTPUT as GRAPH_OUTPUT

root = Path(__file__).parent
source = (root / 'presentations/kaheni_presentation.html').read_text(encoding='utf-8')
css = re.search(r'<style>(.*?)</style>', source, re.S)[1]
body = source.split('</style>', 1)[1].split('</html>', 1)[0]


def block_edges(r,t):
    return [(t*i+j,t*i+rho) for i in range(r) for j in range(t) for rho in range(t)]


cases=worked_examples()
example_count=0


def example(title,layers,edges):
    global example_count
    case_layers,case_edges,focus,_=cases[example_count]
    assert case_layers==layers and list(case_edges)==list(edges)
    example_count+=1
    a,b,c,d=layers
    all_labels=a+b+c+d
    weights=([abs(x-y) for x in a for y in b]+[abs(b[i]-c[j]) for i,j in edges]
             +[abs(x-y) for x in c for y in d])
    q=len(weights)
    assert len(set(all_labels)) == len(all_labels) and min(all_labels) == 0 and max(all_labels) == q
    assert sorted(weights) == list(range(1,q+1))

    def row(name,values):
        return f'<tr><th>{name}</th><td>{values}</td></tr>'

    def table(rows):
        return '<table class="example" dir="ltr">'+''.join(rows)+'</table>'

    def line(items):
        return ' &nbsp; '.join(items)

    vertices=table(row(key,line(f'{key}{i}={v}' for i,v in enumerate(values)))
                   for key,values in zip('ABCD',layers))
    ab=table(row(f'A{i}',line(f'B{j}:{abs(x-y)}' for j,y in enumerate(b))) for i,x in enumerate(a))
    middle=table(row(f'C{j}',line([f'B{i}:{abs(b[i]-y)}' for i,w in edges if w==j]
                                  +[f'D{l}:{abs(y-x)}' for l,x in enumerate(d)])) for j,y in enumerate(c))
    labels={f'{name}{i}':v for name,layer in zip('ABCD',layers) for i,v in enumerate(layer)}
    u,v=focus
    x,y=sorted((labels[u],labels[v]),reverse=True)
    walk=(f'<p>در شکل {example_count}، یال میان <span class="ltr">{u}</span> و '
          f'<span class="ltr">{v}</span> قرمز است. عدد آن '
          f'<span class="ltr">|{x} − {y}| = {x-y}</span> است. همهٔ عددهای یال از ۱ تا {q} یک بار ظاهر می‌شوند.</p>')
    return (f'<h2>{title}</h2>{walk}<p>برچسب رأس‌ها</p>{vertices}'
            f'<p>اختلاف هر یالِ متصل به A</p>{ab}'
            f'<p>اختلاف هر یالِ متصل به C، با رأس‌های B و D</p>{middle}')


def page(title,items):
    return '<!-- PAGE --><header><h1>'+title+'</h1></header>'+''.join(items)


small_circ,small_edges=circ(3,2)
cover,cover_edges=circ(3,2,3)
body += page('نمونهٔ عددی · ۱',[
    '<p>در جدول رأس‌ها، B0=0 یعنی برچسب رأس B0 برابر صفر است. در سطر A0، خانهٔ B0:32 یعنی اختلاف برچسب‌های دو سر یال A0 و B0 برابر ۳۲ است. شماره‌گذاری از صفر آغاز می‌شود.</p>',
    example('قضیهٔ ۱ · دو مؤلفهٔ چهارتایی',blowup(2,2,2,1),block_edges(2,2)),
    '<h2>شکل · دور نخست هسته با عددهای روی یال‌ها</h2>',
])
body += page('نمونهٔ عددی · ۲',[
    example('قضیهٔ ۲ · سه مؤلفهٔ چهارتایی',odd_blocks(2,3,2,1),block_edges(3,2)),
])
body += page('نمونهٔ عددی · ۳',[
    example('قضیهٔ ۳ · دو مؤلفهٔ چهارتایی و هر دو اندازهٔ بیرونی ۲',paired(2,2,2,2),block_edges(2,2)),
])
body += page('نمونهٔ عددی · ۴',[
    example('قضیهٔ ۴ · هستهٔ دوری و ۴۸ یال',small_circ,small_edges),
])
body += page('نمونهٔ عددی · ۵',[
    example('قضیهٔ ۵ · سه نسخه از هستهٔ بذر و ۱۴۴ یال',cover,cover_edges),
    '<p>در این نمونه ۱۸ رأس در هر لایهٔ میانی داریم. شماره‌های B و C در جدول از چپ به راست و به ترتیب سازنده آمده‌اند.</p>',
])
body += page('هستهٔ دوری با یک اندازهٔ بیرونی کوچک',[
    '<h2>قضیهٔ ۶ · هستهٔ دوری با n=6 و t=3</h2>',
    '<p>اگر یکی از اندازه‌های بیرونی ۲ یا ۴ باشد، اندازهٔ دیگر دلخواه است. اگر یکی ۱ یا ۳ باشد، هر اندازهٔ زوج برای سمت دیگر جواب می‌دهد.</p>',
    '<p><b>اثبات.</b> اندازهٔ ثابت را k بگیرید. در بذر، برچسب‌های B مضرب‌های g از صفر تا 5g هستند و m=g است. برای k=1,3 از g=2 و برای k=2,4 از g=1 استفاده کنید. در هر گام، g رأس A با برچسب‌های q+6g تا q+6g−g+1 اضافه کنید. اختلاف‌های این رأس‌ها دقیقاً 6g عدد بعد از q هستند و برچسب‌های تازه از همهٔ برچسب‌های قبلی بزرگ‌ترند.</p>',
    '<div class="math">k=1: B=(0,2,4,6,8,10), C=(3,11,16,24,25,14), D=(1)<br>k=2: B=(2,0,1,5,3,4), C=(8,16,28,30,14,24), D=(31,6)<br>k=3: B=(0,2,4,6,8,10), C=(12,24,30,37,21,11), D=(1,3,5)<br>k=4: B=(3,2,0,1,4,5), C=(39,35,31,27,41,43), D=(44,45,20,19)</div>',
    '<p>در بذرهای k=1,2,3,4 به ترتیب A=(36,35)، A=(36)، A=(48,47) و A=(48) است. جدول زیر نمونهٔ نخست را کامل نشان می‌دهد.</p>',
])
body += page('نمونهٔ عددی · ۶',[
    example('قضیهٔ ۶ · برچسب‌های بذر با m=2 و k=1',fixed(2,1),small_edges),
])
body += page('هستهٔ دوری با درجهٔ ۴',[
    '<h2>قضیهٔ ۷ · هستهٔ دوری با n=8 و t=4</h2>',
    '<p>اگر یکی از اندازه‌های بیرونی مضرب ۴ باشد، اندازهٔ دیگر دلخواه است.</p>',
    '<p><b>اثبات.</b> فرض کنید m مضرب ۴ است. هر B به چهار C متوالی وصل می‌شود. از فرمول زیر استفاده کنید.</p>',
    '<div class="math">B=(0,12,28,8,24,4,20,16)<br>C=8k+27+(0,1,4,5,2,3,6,7)<br>D(l)=34+8l, &nbsp; A(4p+e)=8(k+8+4p)−e</div>',
    '<p>اختلاف‌های CD دقیقاً ۱ تا 8k هستند. پس از کم‌کردن 8k از ۳۲ اختلاف هسته، دقیقاً اعداد ۱ تا ۳۲ باقی می‌مانند. چون B همهٔ مضرب‌های ۴ از صفر تا ۲۸ را دارد، هر دستهٔ چهارتایی A پس از آن ۳۲ اختلاف متوالی می‌سازد. بازه‌های رأس‌ها به ترتیب B، D، C و A جدا هستند.</p>',
    '<p>اندیس l از صفر تا k−1، اندیس p از صفر تا m/4−1 و اندیس e از صفر تا ۳ است.</p>',
])
body += page('نمونهٔ عددی · ۷',[
    example('قضیهٔ ۷ · هستهٔ دوری، m=4 و k=1',circ8(4,1),[(i,(i+j)%8) for i in range(8) for j in range(4)]),
])
body += page('هستهٔ متصلِ دیگری با درجهٔ ۴',[
    '<h2>قضیهٔ ۸ · هستهٔ غیردوری با n=8 و t=4</h2>',
    '<p>برای هستهٔ زیر، هرگاه m مضرب ۴ باشد، k دلخواه است و اعلاگراف گریسفول است. برای هستهٔ ترانهاده، k مضرب ۴ و m دلخواه است.</p>',
    '<div class="math">B0: 0,1,2,3 &emsp; B1: 0,1,6,7<br>B2: 2,3,4,5 &emsp; B3: 0,1,6,7<br>B4: 2,3,4,5 &emsp; B5: 0,1,6,7<br>B6: 2,3,4,5 &emsp; B7: 4,5,6,7</div>',
    '<p><b>اثبات.</b> شماره‌های هر سطر، همسایه‌ها در لایهٔ C هستند. برچسب‌های رأس را از قضیهٔ ۷ بگیرید. اختلاف‌های AB و CD همان قبلی‌اند. بعد از کم‌کردن 8k از اختلاف‌های هستهٔ جدید، جدول زیر به دست می‌آید.</p>',
    '<div class="math">27,28,31,32 &emsp; 15,16,21,22<br>3,4,1,2 &emsp; 19,20,25,26<br>7,8,5,6 &emsp; 23,24,29,30<br>11,12,9,10 &emsp; 13,14,17,18</div>',
    '<p>جدول هر عدد ۱ تا ۳۲ را یک بار دارد. پس همراه با دو دستهٔ بیرونی، همهٔ اختلاف‌ها پوشش داده می‌شوند. هسته متصل است و دو رأس B1 و B3 همسایه‌های یکسان دارند. چنین جفتی در هستهٔ دوریِ قضیهٔ ۷ وجود ندارد.</p>',
])
body += page('نمونهٔ عددی · ۸',[
    example('قضیهٔ ۸ · هستهٔ غیردوری، m=4 و k=1',cases[7][0],cases[7][1]),
])
for tag, name in [('header', 'head'), ('footer', 'foot')]:
    body = re.sub(f'<{tag}(?: [^>]*)?>', f'<div class="{name}" dir="rtl">', body).replace(f'</{tag}>', '</div>')
    css = css.replace(tag, f'.{name}')
# MuPDF interprets left/right relative to RTL direction. Keep this adjustment
# here so the editable HTML retains normal browser alignment semantics.
body = re.sub(r'<(p|h1|h2)>', r'<\1 dir="rtl" style="text-align:left">', body)
body = re.sub(r'<span class="ltr">(.*?)</span>',
              lambda match:'<span class="ltr" dir="ltr">'+match[1].replace(' ','\u00a0')+'</span>',body)
body = body.replace('<div class="math">', '<div class="math" dir="ltr">')
css = re.sub(r'@page\s*\{[^}]*\}', '', css)
css += '''
@font-face { font-family: Tahoma; src: url(tahoma.ttf); }
@font-face { font-family: Tahoma; font-weight: bold; src: url(tahomabd.ttf); }
p,h1,h2,.head,.foot { text-align: left; }
table.example { width: 100%; border-collapse: collapse; margin: 3px 0 7px; color: #172533; }
.example th, .example td { border: 1px solid #cddce3; text-align: left;
    padding: 2px 6px; font: 9pt/1.18 Tahoma, sans-serif; }
.example th { width: 10%; background: #edf3f6; }
'''
import io

page = fitz.paper_rect('a4')
buffer = io.BytesIO()
writer = fitz.DocumentWriter(buffer)
for number, page_body in enumerate(body.split('<!-- PAGE -->'), start=1):
    story = fitz.Story(html=page_body, user_css=css, archive=fitz.Archive(r'C:\Windows\Fonts'))
    device = writer.begin_page(page)
    more, _ = story.place(page + (54, 45, -54, -45))
    story.draw(device)
    writer.end_page()
    if more:
        writer.close()
        raise ValueError(f'Content exceeds page {number}')
writer.close()

# Draw one component of the first worked example with the edge weights.
with fitz.open(stream=buffer.getvalue(), filetype='pdf') as pdf:
    p = pdf[3]
    nodes = [('B0',0,190,575),('C0',16,405,575),('B1',1,405,705),('C1',14,190,705)]
    ink = (0.13,0.31,0.41)
    def centered(text,x,y,size):
        width=fitz.get_text_length(text,fontname='helv',fontsize=size)
        p.insert_text((x-width/2,y),text,fontsize=size,color=ink)
    for (_,v,x,y),(_,w,x2,y2) in zip(nodes,nodes[1:]+nodes[:1]):
        p.draw_line((x,y),(x2,y2),color=ink,width=1.5)
        mx,my=(x+x2)/2,(y+y2)/2
        p.draw_rect((mx-14,my-10,mx+14,my+10),color=ink,fill=(1,1,1),width=.6)
        centered(str(abs(v-w)),mx,my+4,11)
    for name,value,x,y in nodes:
        p.draw_circle((x,y),22,color=ink,fill=(.92,.95,.97),width=1)
        centered(name,x,y-3,10)
        centered(str(value),x,y+10,10)
    draw_examples()
    graph_pages = []
    for number in range(1,len(cases)+1):
        with fitz.open(GRAPH_OUTPUT/f'example_{number:02}.pdf') as illustration:
            source=illustration[0].rect
            width=page.height if source.width>=source.height else page.height*1.12
            height=width*source.height/source.width
            graph_page=pdf.new_page(width=width,height=height)
            graph_page.show_pdf_page(graph_page.rect,illustration,0)
            graph_pages.append([1,f'شکل کامل نمونهٔ {number}',len(pdf)])
    pdf.set_toc([[1,'قضیه‌ها و مثال‌های عددی',1]]+graph_pages)
    pdf.save(root / 'presentations/kaheni_presentation.pdf',garbage=4,deflate=True)
