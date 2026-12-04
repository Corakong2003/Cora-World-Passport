// Render the approved offline app at native size. Supply HTML and output directory.
const fs=require('fs'),{pathToFileURL}=require('url'),{chromium}=require('playwright');
(async()=>{
 const [html,dir]=process.argv.slice(2);fs.mkdirSync(dir,{recursive:true});
 const b=await chromium.launch({channel:'chrome'});
 try{
 const p=await b.newPage({viewport:{width:480,height:650},deviceScaleFactor:1});
 await p.goto(pathToFileURL(html).href+'#letters');
 await p.evaluate(()=>{document.querySelector('main').remove();document.body.className='';document.body.style='margin:0';$('board').style='display:block;width:240px;padding:0';});
 await p.addStyleTag({content:'.cookie{animation:none;transform:translate(-4px,4px) scale(.65)}.strip{background:#19394d;color:#fff6d2;font:16px/30px Hand;text-align:center}.clock{background:#e3f5ff;color:#174d62;width:240px;height:320px;padding-top:52px;font:18px/32px Hand}.clock small{font:15px/26px Hand;letter-spacing:0}.spark{background:#254050;font:26px/32px sans-serif;width:32px;text-align:center}'});
 const list=[];
 async function shot(name,expr,x=0,y=0,width=240,height=320){
 await p.evaluate(async expr=>{$('board').innerHTML=eval(expr);document.body.offsetWidth;await document.fonts.ready;await Promise.all([...document.images].map(i=>i.decode()))},expr);
 await p.screenshot({path:dir+'/'+name+'.png',clip:{x,y,width,height}});list.push(name);
 }
 for(let i=0;i<2;i++)await shot('HOME'+i,'choice='+i+';home()');
 for(let i=0;i<4;i++)await shot('LETTER'+i,'letter('+i+')');
 await shot('SLEEP','phase=2;game()');
 for(let j=0;j<2;j++){
 const prefix=j?'G':'W';
 for(let i=0;i<3;i++)await shot(prefix+'BAR'+i,'phase='+j+';act='+i+';game()',0,237,240,83);
 for(let [name,busy,blink,dirty] of [['IDLE','',0,0],['DIRTY','',0,1],['BLINK','',1,0],['DBLINK','',1,1],['FEED','吃',0,1],['HAPPY','开心',0,0],['DHAPPY','开心',0,1],['CLEAN','干净',0,0],['EMPTY','空',0,0]]){
 await p.addStyleTag({content:'.cookie{transform:translate('+(j?'-2px,15px':'-1px,6px')+') scale(.65)}'});
 await shot(prefix+name,'phase='+j+';busy="'+busy+'";blink='+blink+';dirty='+dirty+';game()',0,0,240,237);
 }}
 for(let i=0;i<2;i++)await shot('TIME'+i,JSON.stringify('<div class="clock">校准北京时间<br><small>断电后请核对时间</small><br><br><br>正在调整'+(i?'分钟':'小时')+'<br><small>上加　下减　确定'+(i?'保存':'下一步')+'<br>长按确定返回</small></div>'));
 await shot('HINT',JSON.stringify('<div class="strip">长按确定返回</div>'),0,0,240,30);
 for(let i=0;i<5;i++)await shot('STAR'+i,JSON.stringify('<div class="spark" style="color:'+['#687880','#9b936e','#d4a84a','#ffcd58','#fff5be'][i]+'">★</div>'),0,0,32,32);
 fs.writeFileSync(dir+'/order.json',JSON.stringify(list));
 }finally{await b.close()}
})()
