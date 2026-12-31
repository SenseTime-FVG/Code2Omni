// Run with Node.js >=22.13. No dependencies, network, playback or media export.
// verify checks the compiled timeline and in-memory mix, not perceived quality.
import { test, after } from 'node:test'
import assert from 'node:assert/strict'
import { createHash } from 'node:crypto'
import { spawnSync } from 'node:child_process'
import { mkdtempSync, readFileSync, writeFileSync, unlinkSync, rmdirSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'

const cli = join(import.meta.dirname, 'omni.mjs')
const example = name => name.startsWith('showcase/') ? join(import.meta.dirname, '..', 'assets', 'examples', name) : join(import.meta.dirname, 'fixtures', name)
const dir = mkdtempSync(join(tmpdir(), 'code2omni-check-'))
const files = new Set()
function temp(name, content) {
  const path = join(dir, name)
  files.add(path)
  if (content !== undefined) writeFileSync(path, content, {flag:'wx'})
  return path
}
after(() => {
  for (const file of files) {
    try { unlinkSync(file) } catch (e) { if (e.code !== 'ENOENT') throw e }
  }
  rmdirSync(dir)
})

function run(args, rejection) {
  const r = spawnSync(process.execPath, [cli, ...args], {cwd:dir, encoding:'utf8', timeout:30000})
  if (r.error) throw r.error
  assert.equal(r.status, rejection ? 1 : 0, r.stderr || r.signal || 'unexpected CLI status')
  if (rejection) assert.match(r.stderr, rejection)
  return r.stdout
}
function verify(path) {
  const p = JSON.parse(run(['verify', path]))
  assert.equal(p.rate, 48000)
  assert.equal(p.audio.silent, false)
  assert.ok(p.audio.peak > 0 && p.audio.peak <= 1)
  return p
}
const event = (p, id) => p.events.find(e => e.id === id)
const breath = readFileSync(example('breath.svg'), 'utf8')

test('接触 · 延长下落后，琴音与字幕跟着触地时刻移动',()=>{
  const src=readFileSync(example('start.svg'),'utf8')
  for (const ms of [1000,1200]) {
    const p=verify(temp('drop-'+ms+'.svg',src.replace('dur="1s"','dur="'+ms+'ms"')))
    const expected=(200+ms)*48
    assert.equal(event(p,'drop').end,expected)
    assert.equal(event(p,'tone').start,expected)
    assert.equal(p.captions[0].start,expected)
  }
})

test('字位 · 增加 6 帧停顿只推迟第二字、字幕、灯光和琴音 192 ms',()=>{
  const src=readFileSync(example('cue.svg'),'utf8')
  const pause=src.replace('# 停顿\n','# 停顿\n'+'_\n'.repeat(6))
  const a=verify(example('cue.svg')), b=verify(temp('cue-pause.svg',pause))
  const guide=p=>event(p,'guide')
  assert.equal(guide(a).kind,'mdct')
  assert.deepEqual(guide(a).words.map(w=>w.char),['点','亮'])
  assert.deepEqual(guide(a).words[0],guide(b).words[0])
  const at=p=>guide(p).words[1].start
  assert.equal(at(b)-at(a),9216)
  for (const p of [a,b]) {
    for (const id of ['light','tone']) assert.equal(event(p,id).start,at(p))
    assert.equal(p.captions.at(-1).start,at(p))
  }
})

test('问答 · 只移动答句的入口，保留问句及后三音间隔',()=>{
  const src=readFileSync(example('fireflies.svg'),'utf8')
  const a=verify(example('fireflies.svg')), b=verify(temp('earlier.svg',src.replace('ask3.end+1.1s','ask3.end+0.5s')))
  for (const [i,id] of ['ask','say'].entries()) {
    const delta=i===0?0:-28800
    for (const prefix of [id,i===0?'left':'right']) for (const n of [1,2,3])
      assert.equal(event(b,prefix+n).start-event(a,prefix+n).start,delta)
    assert.equal(b.captions[i].start-a.captions[i].start,delta)
  }
})

test('普通话 · 11 字共用一条音轨，停顿后第六字同步显色', () => {
  const p = verify(example('breath.svg'))
  const w = event(p, 'line').words
  assert.equal(w.map(x => x.char).join(''), '马上圣诞了好激动好开心')
  assert.equal(w[5].start - w[4].end, 3072)
  assert.equal(event(p, 'accent').start, w[5].start)
  assert.equal(w[5].start, 47616)
})

test('MDCT · 雨声原谱对照保留字位、气口、画面重音和总时长',()=>{
  const svg=example('rain-voice.svg')
  const raw=readFileSync(svg,'utf8').replace(' phrasing="natural" inhale="0.36"','')
  const a=verify(temp('rain-plain.svg',raw)), b=verify(svg)
  assert.equal(a.samples,158208)
  assert.equal(b.samples,a.samples)
  assert.deepEqual(a.events,b.events)
  assert.deepEqual(a.captions,b.captions)
  const words=event(b,'line').words
  assert.equal(words.length,12)
  assert.equal(words[6].start-words[5].end,12288)
  assert.equal(event(b,'accent').start,82944)
  assert.notEqual(b.audio.peak,a.audio.peak)
})

test('MDCT · 旧谱保留原声，连读不改变字位，拒绝非法模式与越界换气量',()=>{
  const mode=(name,attrs)=>temp(name+'.svg',breath.replace('<omni:mdct ','<omni:mdct '+attrs+' '))
  const plain=verify(mode('plain','phrasing="plain"'))
  assert.deepEqual(plain,verify(example('breath.svg')))
  const natural=verify(mode('natural','phrasing="natural"'))
  assert.deepEqual(natural.events,plain.events)
  assert.equal(natural.samples,plain.samples)
  assert.notEqual(natural.audio.peak,plain.audio.peak)
  run(['check',mode('bad-phrasing','phrasing="bad"')],/phrasing/)
  run(['check',mode('over','phrasing="natural" inhale="1.1"')],/inhale/)
})

test('气口 · 仅延长逗号 320 ms 并放宽总时长，后半句和显色同移 15360 采样', () => {
  const changed = breath.replace('# 停顿\n', '# 停顿\n' + '_\n'.repeat(10))
    .replace('dur="2.368s"', 'dur="2.688s"')
  const before = verify(example('breath.svg'))
  const after = verify(temp('pause.svg', changed))
  const starts = p => event(p, 'line').words.map(w => w.start)
  assert.deepEqual(starts(after), starts(before).map((t, i) => i < 5 ? t : t + 15360))
  assert.equal(event(after, 'accent').start, event(before, 'accent').start + 15360)
})

test('MDCT · 低中高的三次字幕和点亮时刻跟随字位，钢琴按指定偏移起音',()=>{
  const source=readFileSync(example('word.svg'),'utf8')
  const p=verify(temp('offset.svg',source.replace('begin="guide.word(2)"','begin="guide.word(2)+125ms"')))
  const words=event(p,'guide').words
  for (const [i,name] of ['low','mid','high'].entries()) {
    const w=words[i]
    assert.equal(w.char,'低中高'[i])
    assert.equal(p.captions[i].start,w.start)
    assert.equal(event(p,'abc'[i]).start,w.start)
    assert.equal(event(p,name).start,w.start+(i===1 ? 6000 : 0))
  }
})

test('三维 · 六个机位，啮合镜头与声音和字幕同步', () => {
  const p = verify(example('gears.svg'))
  assert.equal(p.cinema.shots.length, 6)
  const shot = p.cinema.shots[1]
  assert.equal(shot.start, 96000)
  for (const id of ['mesh', 'pin0', 'focusMesh']) assert.equal(event(p,id).start, shot.start)
  assert.equal(p.captions.find(c => c.text === shot.caption).start, shot.start)
})

test('五线谱 · 两行各八小节，48 个音符均有同步高亮', () => {
  const input = example('ode.score.json')
  const score = JSON.parse(readFileSync(input, 'utf8'))
  assert.deepEqual(score.staves.map(s => s.bars.length), [8,8])
  assert.match(score.title, /贝多芬.*欢乐颂.*Code2Omni/)
  const [melody, bass] = score.staves
  const degrees = melody.bars.map(bar => bar.split(' ').map(n => 'CDEFG'.indexOf(n[0])+1).join(''))
  assert.deepEqual(degrees, ['3345','5432','1123','322','3345','5432','1123','211'])
  assert.deepEqual(bass.bars, [
    'C3:2 D3:2', 'G2:2 B2:2', 'A2:2 F2:2', 'C3:2 G2+B2:2',
    'C3:2 D3:2', 'G2:2 E3:2', 'F3:2 D3:2', 'G2:2 C3+E3:2',
  ])
  const output = temp('ode.svg')
  run(['score2svg', input, '--scene', '-o', output])
  const p = verify(output)
  assert.equal(p.samples, Math.round(32 * 60 / 108 * 48000))
  const notes = p.events.filter(e => e.kind === 'note')
  assert.equal(notes.length, 48)
  for (const n of notes) assert.ok(p.events.some(e =>
    e.kind === 'motion' && e.begin === n.id+'.begin' && e.start === n.start))
})

test('MusicXML · 120 BPM 下四分休止符推迟起音 24000 采样', () => {
  const input = temp('rest.musicxml', `<score-partwise version="4.0">
    <part-list><score-part id="P1"><part-name>Piano</part-name></score-part></part-list>
    <part id="P1"><measure number="1"><attributes><divisions>1</divisions>
    <time><beats>2</beats><beat-type>4</beat-type></time></attributes>
    <note><rest/><duration>1</duration></note>
    <note><pitch><step>C</step><octave>4</octave></pitch><duration>1</duration></note>
    </measure></part></score-partwise>`)
  const output = temp('rest.svg')
  run(['score2svg', input, '--bpm', '120', '--scene', '-o', output])
  const p = verify(output)
  assert.equal(p.samples, 48000)
  assert.deepEqual(p.events.filter(e => e.kind === 'note').map(e => e.start), [24000])
})

test('输入校验 · 拒绝不存在的第 12 个字位', () => {
  const bad = temp('bad.svg', breath.replace('line.word(6)', 'line.word(12)'))
  run(['check', bad], /旁白字位不存在 line\.word\(12\)/)
})

test('精选案例 · 七份原稿哈希、总时长、同步事件、非静音输出', () => {
  const manifest=JSON.parse(readFileSync(example('showcase/verification.json'),'utf8'))
  assert.equal(manifest.files.length,7)
  for (const record of manifest.files) {
    const path=example('showcase/'+record.file)
    assert.equal(createHash('sha256').update(readFileSync(path)).digest('hex'),record.sha256)
    const p=verify(path)
    assert.equal(p.samples,record.samples)
    assert.equal(p.events.length,record.events)
    assert.equal(p.objects,record.objects)
    assert.equal(p.duration,record.duration)
  }
})
