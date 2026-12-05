// Dependency-free Node.js 18+ renderer. No network access or Git writes.
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const model=JSON.parse(fs.readFileSync(path.join(root,'docs/readme-showcase/PROGRESS.json'),'utf8'));

// Reject malformed ledger input before rendering or writing any file.
function validate(m) {
  if (m.schema !== 2 || !/^[0-9a-f]{40}$/.test(m.runtime_sha)) throw Error('Invalid ledger schema or runtime SHA');
  const rows = Object.values(m.groups).flat();
  const ids = new Set();
  for (const row of rows) {
    if (row.length !== 6 || typeof row[0] !== 'string' || ids.has(row[0]) ||
        ![0, 1].includes(row[2]) || ![0, 1].includes(row[3]) ||
        ![0, 1, null].includes(row[4]) || typeof row[5] !== 'string' || !row[5].trim())
      throw Error('Invalid or duplicate criterion: ' + row[0]);
    ids.add(row[0]);
  }
  const cards = new Set();
  for (const card of m.cards) {
    const [id, title, key, group] = card;
    if (card.length !== 7 || !/^(nav|feature|evidence|ecosystem)-[a-z0-9-]+$/.test(id) ||
        cards.has(id) || typeof title !== 'string' ||
        !['release','development','documentation','community','technology','gaming','projects','research'].includes(key) ||
        (Array.isArray(group) && (!group.length || new Set(group).size !== group.length || group.some(x => !ids.has(x)))) ||
        (typeof group === 'string' && group !== 'all' && !Object.hasOwn(m.groups, group)) ||
        (group !== null && !Array.isArray(group) && typeof group !== 'string'))
      throw Error('Invalid card: ' + id);
    cards.add(id);
  }
  if (cards.size !== 22 || !m.gates.length || m.gates.some(g => typeof g.accepted !== 'boolean' || !g.criterion))
    throw Error('Invalid card or gate inventory');
}
validate(model);

function render(m){
const all=Object.values(m.groups).flat(),stats=rs=>[2,3,4].map(k=>[rs.filter(r=>r[k]===1).length,rs.filter(r=>r[k]!==null).length]),pct=(n,d)=>d?Math.round(n/d*1000)/10:null,esc=s=>String(s).replaceAll("&","&amp;").replaceAll("<","&lt;").replaceAll(">","&gt;").replaceAll('"',"&quot;"),out={};
const colors={release:["#166534","#86efac"],development:["#1d4ed8","#93c5fd"],documentation:["#6b21a8","#d8b4fe"],community:["#9d174d","#f9a8d4"],technology:["#1d4ed8","#93c5fd"],gaming:["#6b21a8","#d8b4fe"],projects:["#80552e","#d5ab7e"],research:["#115e59","#99f6e4"]};
const icons={release:"M12 3v12m-5-5 5 5 5-5M4 16v4h16v-4",development:"m8 6-6 6 6 6m8-12 6 6-6 6m-2-14-4 16",documentation:"M12 5v15M3 4c4-1 6 0 9 2 3-2 5-3 9-2v15c-4-1-6 0-9 2-3-2-5-3-9-2z",community:"M3 20v-3a6 6 0 0 1 12 0v3M9 4a3 3 0 1 1 0 6 3 3 0 1 1 0-6M16 4a3 3 0 0 1 0 6m2 4a5 5 0 0 1 3 4v2",technology:"M5 5h14v14H5zM9 9h6v6H9zM9 2v3m6-3v3M9 19v3m6-3v3M2 9h3m-3 6h3m14-6h3m-3 6h3",gaming:"M7 7h10a4 4 0 0 1 4 3l1 6a3 3 0 0 1-5 2l-3-3h-4l-3 3a3 3 0 0 1-5-2l1-6a4 4 0 0 1 4-3zM7 10v5m-2-2.5h4m7-.5h.1m3 2h.1",projects:"M3 6h7l2 3h9v11H3z",research:"M9 3h6m-5 0v7l-6 9a1 1 0 0 0 1 2h14a1 1 0 0 0 1-2l-6-9V3M8 15h8"};
const labels=["Implementation","Automated evidence","Live evidence"],gate=m.gates.filter(g=>g.accepted).length;
for(const dark of [false,true]){const t=dark?{panel:"#171723",line:"#493749",title:"#f5e9dc",sub:"#cbc1cf",gold:"#d5ab7e"}:{panel:"#faf8f6",line:"#e1d8d8",title:"#251f29",sub:"#524958",gold:"#80552e"},suffix=dark?"-dark":"";
for(const [id,title,key,group,line1,line2,cta] of m.cards){const ac=colors[key][+dark],rs=group==="all"?all:Array.isArray(group)?all.filter(r=>group.includes(r[0])):group?m.groups[group]:null;if(group&&!rs?.length)throw Error("Unknown group");let metrics="",desc=`${line1}. ${line2}.`;if(rs){stats(rs).forEach(([n,d],i)=>{const y=137+i*29,p=pct(n,d),value=d?`${p}% · ${n}/${d}`:"N/A";metrics+=`<text x="24" y="${y}" font-size="11.5" fill="${t.sub}">${labels[i]}</text><text x="396" y="${y}" text-anchor="end" font-size="12" font-weight="700" fill="${ac}">${value}</text><rect x="24" y="${y+6}" width="372" height="6" rx="3" fill="${t.line}"/>${n?`<rect x="24" y="${y+6}" width="${372*n/d}" height="6" rx="3" fill="${ac}"/>`:""}`;desc+=` ${labels[i]} ${value}.`;});const label=group==="all"?`Release gates: ${gate}/${m.gates.length} · not approved`:"Current release acceptance: pending";metrics+=`<text x="24" y="226" font-size="11" fill="${t.gold}">${label}</text>`;desc+=" "+label;}else metrics=`<text x="24" y="161" font-size="13" fill="${t.gold}">${id==="evidence-linux"?"Native compatibility: not measured":id.startsWith("ecosystem")?"Independent project evidence":"Quick navigation"}</text>`;
out[`docs/assets/readme/${id}${suffix}.svg`]=`<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 420 270" role="img" aria-labelledby="title desc"><title id="title">${esc(title)}</title><desc id="desc">${esc(desc)}</desc><rect x="1" y="1" width="418" height="268" rx="13" fill="${t.panel}" stroke="${t.line}" stroke-width="1.8"/><path d="M14 16v44" stroke="${t.gold}" stroke-width="2.5"/><rect x="22" y="16" width="44" height="44" rx="10" fill="${ac}" fill-opacity=".13"/><g transform="translate(31 25)" fill="none" stroke="${ac}" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="${icons[key]}"/></g><g font-family="Arial,Helvetica,sans-serif"><text x="80" y="36" font-size="${title.length>23?19:21}" font-weight="700" fill="${t.title}">${esc(title)}</text><text x="80" y="55" font-size="10" letter-spacing=".5" fill="${ac}">${rs?"CANDIDATE EVIDENCE":"PROJECT NAVIGATION"}</text><text x="24" y="86" font-size="14" fill="${t.sub}">${esc(line1)}</text><text x="24" y="107" font-size="14" fill="${t.sub}">${esc(line2)}</text>${metrics}<path d="M22 239h376" stroke="${t.line}"/><text x="24" y="257" font-size="12" font-weight="700" fill="${ac}">${esc(cta)}</text><path d="M374 252h20m-7-7 7 7-7 7" fill="none" stroke="${ac}" stroke-width="1.8"/></g></svg>\n`;}
const values=[...stats(all),[gate,m.gates.length]],names=[...labels,"Release gates"];let grid="";values.forEach(([n,d],i)=>{const x=20+i%2*424,y=82+Math.floor(i/2)*112;grid+=`<rect x="${x}" y="${y}" width="412" height="100" rx="11" fill="${t.panel}" stroke="${t.line}"/><text x="${x+16}" y="${y+24}" font-size="14" fill="${t.sub}">${names[i]}</text><text x="${x+16}" y="${y+57}" font-size="25" font-weight="700" fill="${t.title}">${pct(n,d)}%</text><text x="${x+396}" y="${y+54}" text-anchor="end" font-size="13" fill="${t.sub}">${n}/${d}</text><rect x="${x+16}" y="${y+70}" width="380" height="9" rx="4" fill="${t.line}"/>${n?`<rect x="${x+16}" y="${y+70}" width="${380*n/d}" height="9" rx="4" fill="${t.gold}"/>`:""}`;});
out[`docs/assets/readme/project-status${suffix}.svg`]=`<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 880 350" role="img" aria-labelledby="title desc"><title id="title">Complete CCOD candidate evidence</title><desc id="desc">${esc(values.map(([n,d],i)=>`${names[i]} ${n}/${d}`).join("; "))}. Not overall game completion.</desc><rect x="1" y="1" width="878" height="348" rx="16" fill="${t.panel}" stroke="${t.line}"/><g font-family="Arial,Helvetica,sans-serif"><text x="20" y="31" font-size="11" letter-spacing="2" fill="${t.gold}">CCOD / CANDIDATE ${m.runtime_sha.slice(0,7).toUpperCase()}</text><text x="20" y="58" font-size="24" font-weight="700" fill="${t.title}">Development evidence</text><text x="860" y="57" text-anchor="end" font-size="13" fill="${t.sub}">${all.length} tracked criteria</text>${grid}<text x="20" y="325" font-size="12" fill="${t.sub}">Historical evidence included · optional backlog excluded · stable release not approved</text></g></svg>\n`;
}return out;
}
const output=render(model);let failures=0;
for(const [name,content] of Object.entries(output)){const file=path.join(root,name);if(process.argv.includes('--check')){if(!fs.existsSync(file)||fs.readFileSync(file,'utf8')!==content){console.error('Stale: '+name);failures++;}}else fs.writeFileSync(file,content);}
if(failures)process.exitCode=1;else console.log(Object.keys(output).length+' SVGs '+(process.argv.includes('--check')?'verified':'generated'));
