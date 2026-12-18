
  (()=>{
    const root=document.getElementById('ala-labeling-explained');
    const plot=root.querySelector('.plot');
    const NS='http://www.w3.org/2000/svg';
    const data={A:[1,0],B:[1,1,1,0,0],C:[1,1,0,0,0],D:[1,0]};
    let mode=window.openai?.widgetState?.modelContent?.focus==='zero-b'?'focus':'all';
    const make=(tag,attrs={},txt)=>{const e=document.createElementNS(NS,tag);for(const[k,v]of Object.entries(attrs))e.setAttribute(k,v);if(txt!==undefined)e.textContent=txt;return e};
    const distance=(p,a,b)=>{const dx=b.x-a.x,dy=b.y-a.y;const t=Math.max(0,Math.min(1,((p.x-a.x)*dx+(p.y-a.y)*dy)/(dx*dx+dy*dy)));return Math.hypot(p.x-a.x-t*dx,p.y-a.y-t*dy)};
    function graph(w,parts,title){
      const svg=make('svg',{width:w,height:535,viewBox:`0 0 ${w} 535`,role:'img','aria-label':title});
      svg.append(make('title',{},title));
      svg.append(make('desc',{},'عدد داخل هر دایره برچسب رأس است. عدد کنار هر یال قدرمطلق اختلاف دو سر آن است. در بخش B فقط b4 و b5 صفرند.'));
      const nodes=[],edges=[];
      parts.forEach((name,index)=>{
        const x=42+(w-84)*index/(parts.length-1);
        svg.append(make('text',{x,y:22,'text-anchor':'middle',fill:'var(--foreground)'},name));
        data[name].forEach((value,i)=>nodes.push({part:name,id:name.toLowerCase()+(i+1),value,x,y:data[name].length===2?170+i*200:75+i*100}));
      });
      for(let j=0;j<parts.length-1;j++){
        const l=nodes.filter(n=>n.part===parts[j]),r=nodes.filter(n=>n.part===parts[j+1]);
        for(const a of l)for(const b of r)edges.push({a,b,value:Math.abs(a.value-b.value),focus:a.part==='B'&&a.value===0||b.part==='B'&&b.value===0});
      }
      edges.forEach(e=>{
        const active=mode==='all'||e.focus;
        const g=make('g',{opacity:active?1:.13});
        g.append(make('line',{x1:e.a.x,y1:e.a.y,x2:e.b.x,y2:e.b.y,stroke:e.value?'var(--viz-series-1)':'var(--muted-foreground)','stroke-width':1.5,...(!e.value?{'stroke-dasharray':'5 4'}:{})}));
        svg.append(g);e.active=active;
      });
      const used=[];
      // Put each label on its own edge, far from vertices, crossings and other labels.
      const order=[...edges].sort((a,b)=>Math.hypot(a.b.x-a.a.x,a.b.y-a.a.y)-Math.hypot(b.b.x-b.a.x,b.b.y-b.a.y));
      for(const e of order){
        const candidates=[];
        for(let i=12;i<=88;i+=2){
          const t=i/100,p={x:e.a.x+t*(e.b.x-e.a.x),y:e.a.y+t*(e.b.y-e.a.y)};
          if(nodes.some(n=>Math.hypot(n.x-p.x,n.y-p.y)<35))continue;
          const clearance=Math.min(...edges.filter(z=>z!==e).map(z=>distance(p,z.a,z.b)));
          const textClear=used.length?Math.min(...used.map(z=>Math.hypot((p.x-z.x)*1.1,p.y-z.y))):100;
          candidates.push({p,score:Math.min(clearance,20)*2+Math.min(textClear,42)-Math.abs(t-.5)});
        }
        candidates.sort((a,b)=>b.score-a.score);
        const p=candidates[0]?.p||{x:(e.a.x+e.b.x)/2,y:(e.a.y+e.b.y)/2};used.push(p);
        const label=make('g',{opacity:e.active?1:.18,'aria-label':`${e.a.id} to ${e.b.id}: ${e.value}`});
        label.append(make('rect',{x:p.x-8,y:p.y-9,width:16,height:18,rx:3,fill:'var(--background)'}));
        label.append(make('text',{x:p.x,y:p.y,'text-anchor':'middle','dominant-baseline':'central',fill:'var(--foreground)'},String(e.value)));
        svg.append(label);
      }
      nodes.forEach(n=>{
        const selected=n.part==='B'&&n.value===0;
        const active=mode==='all'||selected||n.part==='C'||n.part==='A';
        const g=make('g',{opacity:active?1:.3});
        g.append(make('circle',{cx:n.x,cy:n.y,r:17,fill:n.value?'var(--primary)':'var(--background)',stroke:selected?'var(--viz-series-2)':'var(--foreground)','stroke-width':selected?3:1.2}));
        g.append(make('text',{x:n.x,y:n.y,'text-anchor':'middle','dominant-baseline':'central',fill:n.value?'var(--primary-foreground)':'var(--foreground)'},String(n.value)));
        g.append(make('text',{x:n.x,y:n.y-28,'text-anchor':'middle',fill:'var(--foreground)'},n.id));
        svg.append(g);
      });
      return svg;
    }
    function render(){
      plot.replaceChildren();
      const width=Math.max(280,Math.round(plot.getBoundingClientRect().width));
      if(width<600){
        for(const [parts,title]of [[['A','B'],'یال‌های A و B'],[['B','C'],'یال‌های B و C'],[['C','D'],'یال‌های C و D']])plot.append(graph(width,parts,title));
      }else plot.append(graph(width,['A','B','C','D'],'گراف کامل علا با ۱۴ رأس و ۴۵ یال؛ تمام برچسب‌های رأس و یال'));
      root.querySelectorAll('[data-mode]').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.mode===mode)));
    }
    root.querySelectorAll('[data-mode]').forEach(b=>b.addEventListener('click',()=>{
      mode=b.dataset.mode;render();
      window.openai?.setWidgetState?.({modelContent:{focus:mode==='focus'?'zero-b':'all'},privateContent:null})?.catch(()=>{});
    }));
    window.addEventListener('openai:set_globals',e=>{const s=e.detail?.globals?.widgetState?.modelContent;if(s){mode=s.focus==='zero-b'?'focus':'all';render()}});
    let previousWidth=0;
    new ResizeObserver(entries=>{const w=Math.round(entries[0].contentRect.width);if(w!==previousWidth){previousWidth=w;render()}}).observe(plot);
    render();
  })();
  
