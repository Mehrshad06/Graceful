const fs=require('node:fs');
const path=require('node:path');
const {chromium}=require('C:/Program Files/WindowsApps/OpenAI.CodexPrimaryRuntime.v26-1213-1200-0_26.1213.1200.0_x64__3k8sg7r9htsxt/dependencies/node/node_modules/playwright');
const root=path.resolve(__dirname,'..');
const fragment=fs.readFileSync(path.join(root,'reports/paper-labeling-explained.html'),'utf8');
(async()=>{
 const browser=await chromium.launch({headless:true,channel:'msedge'});
 const page=await browser.newPage();
 const errors=[];page.on('pageerror',e=>errors.push(e.message));
 for(const [width,dark] of [[1000,false],[736,true],[320,false],[320,true]]){
  await page.setViewportSize({width:width+32,height:900});
  const css=`:root{--font-size-base:14px;--background:${dark?'#151515':'#ffffff'};--foreground:${dark?'#f0f0f0':'#151515'};--primary:${dark?'#eeeeee':'#222222'};--primary-foreground:${dark?'#111111':'#ffffff'};--muted-foreground:${dark?'#aaaaaa':'#666666'};--viz-series-1:${dark?'#8fbfff':'#235ca0'};--viz-series-2:${dark?'#ffbf6b':'#9a5700'}}body{font:14px Arial,sans-serif;background:var(--background);color:var(--foreground);margin:16px}h3{font-size:14px;font-weight:500;margin:0}.btn{font:inherit;padding:8px 12px;color:inherit;background:transparent;border:1px solid var(--foreground);border-radius:8px}.btn[aria-pressed=true]{background:var(--primary);color:var(--primary-foreground)}.viz-controls{display:flex;flex-wrap:wrap;gap:8px}.text-small{font-size:12px}`;
  await page.setContent(`<style>${css}</style>${fragment}`);
  await page.waitForFunction(()=>document.querySelectorAll('#ala-labeling-explained svg').length>0);
  const expected=width<600?3:1;
  if(await page.locator('#ala-labeling-explained svg').count()!==expected)throw Error('Responsive graph count');
  if(await page.locator('#ala-labeling-explained line').count()!==45)throw Error('Missing edge');
  const initial=await page.locator('#ala-labeling-explained svg').first().getAttribute('height');
  await page.locator('[data-mode=focus]').click();
  if(await page.locator('[data-mode=focus]').getAttribute('aria-pressed')!=='true')throw Error('Focus button failed');
  await page.locator('[data-mode=all]').click();
  await page.screenshot({path:path.join(root,`work/renders/explainer-${width}-${dark?'dark':'light'}.png`),fullPage:true});
  const overflow=await page.evaluate(()=>document.documentElement.scrollWidth>innerWidth);
  if(overflow)throw Error('Horizontal overflow');
  console.log({width,dark,edges:45,graphs:expected,height:initial});
 }
 await browser.close();
 if(errors.length)throw Error(errors.join('\n'));
})();
