(()=> {
 const canvas=document.getElementById('canvas'), game=document.getElementById('game');
 const held=new Set();
 const map={ArrowUp:['ArrowUp','ArrowUp'],ArrowDown:['ArrowDown','ArrowDown'],ArrowLeft:['ArrowLeft','ArrowLeft'],ArrowRight:['ArrowRight','ArrowRight'],KeyZ:['z','KeyZ'],KeyX:['x','KeyX']};
 function key(type,key,code){(canvas||document).dispatchEvent(new KeyboardEvent(type,{key,code,bubbles:true,cancelable:true}));}
 document.querySelectorAll('[data-key]').forEach(b=>{
  const [k,c]=map[b.dataset.key]||[b.dataset.key,b.dataset.key];
  b.addEventListener('pointerdown',e=>{e.preventDefault();b.setPointerCapture?.(e.pointerId);if(!held.has(c)){held.add(c);key('keydown',k,c);}});
  const up=e=>{e.preventDefault();if(held.delete(c))key('keyup',k,c);};
  ['pointerup','pointercancel','lostpointercapture'].forEach(t=>b.addEventListener(t,up));
 });
 function release(){for(const c of held){const k=Object.keys(map).map(x=>map[x]).find(x=>x[1]===c)?.[0]||c;key('keyup',k,c);}held.clear();}
 window.addEventListener('blur',release);document.addEventListener('visibilitychange',()=>{if(document.hidden)release();});
 canvas.addEventListener('pointerdown',()=>canvas.focus());
 if('serviceWorker'in navigator)addEventListener('load',()=>navigator.serviceWorker.register('./sw.js').catch(console.warn));
})();