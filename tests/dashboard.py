from playwright.sync_api import sync_playwright
from pathlib import Path
import re,sys,collections
d=Path(sys.argv[1]) / 'usermods/WLED_Ultimate'
data={}
for f in d.glob('*.h'):
 for name,tag,body in re.findall(r'const char (\w+)\[\] PROGMEM = R"(\w+)\((.*?)\)\2";',f.read_text(),re.S):
  data[name]=body
cpp=(d/'usermod_wled_ultimate.h').read_text()
routes={}
for path,body in re.findall(r'server.on\("([^"]+)", HTTP_GET,(.*?)\n      \}\);',cpp,re.S):
 for k,v in data.items():
  if k in body:routes[path]=v
assert cpp.count('"text/html"') == 1
assert cpp.count('createNestedArray("Ultimate Dashboard")') == 1
assert cpp.count('request->redirect("/ultimate")') == 5
assert 'WLED_ULTIMATE_PAGE' not in cpp
assert not any('href="/ultimate-v' in s for s in routes.values())
mocks={'/json/state':dict(on=True,bri=150,seg=[dict(id=0,fx=1,pal=0,sx=50,ix=90,col=[[255,100,30]],start=0,stop=30)],ultimate={'particleFx':True} ),'/json/info':dict(leds=dict(count=30,fps=42),wifi={'rssi':-55},freeheap=83000,fs={},ver='MM'),'/json/eff':['Solid','Particle','Beat'],'/json/pal':['Warm','Cool'],'/presets.json':{'1':{'n':'Test'}},'/ultimate/api/audio':dict(available=True,level=34,fft=[24]*16),'/ultimate/api/audio-config':dict(available=True,gain=40)}
with sync_playwright() as pw:
 b=pw.chromium.launch(args=['--no-sandbox'])
 for width in [390,1920]:
  p=b.new_page(viewport=dict(width=width,height=850))
  errors=[]; counts=collections.Counter()
  p.on("pageerror",lambda e:errors.append(str(e)+str(e.stack)[:170]))
  def handle(r):
   path=r.request.url.split('test.local')[-1];counts[path]+=1
   if path in routes:r.fulfill(body=routes[path],content_type='text/html' if path=='/ultimate' else 'application/javascript')
   else:r.fulfill(json=mocks.get(path,{}))
  p.route('**/*',handle)
  p.goto('http://test.local/ultimate')
  p.wait_for_timeout(450)
  print(width,errors,p.title(),p.locator('#conn').inner_text(),p.locator('#nav button').count(),p.locator('#v3Fx').count())
  print('duplicates',p.evaluate('Array.from(document.querySelectorAll("[id]")).filter(x=>document.getElementById(x.id)!==x).map(x=>x.id)'))
  assert not errors,errors
  assert p.locator('#nav button').count()==16
  assert p.locator('.page').count()==16
  assert p.evaluate('new Set(Array.from(document.querySelectorAll("[data-setting]"),x=>x.dataset.setting)).size')==10
  assert p.locator('[data-setting]').count()==10
  assert p.evaluate('Array.from(document.querySelectorAll("[id]")).every(x=>document.getElementById(x.id)===x)')
  p.set_default_timeout(4000)
  for n in p.locator('#nav button').evaluate_all('els=>els.map(x=>x.dataset.page)'):
   if width<720 and n not in ['dashboard','lighting','effects','presets','audio']:p.click('#morePages')
   p.click(('#mobileNav' if width<720 else '#nav')+' [data-page="'+n+'"]')
   assert p.locator('#page-'+n).is_visible(),n
   if p.evaluate('document.documentElement.scrollWidth>innerWidth'): print('overflow',n,p.evaluate('document.documentElement.scrollWidth'))
   if n=='studio':
    p.select_option('#v3Fx','2')
    p.wait_for_timeout(1900)
    assert p.input_value('#v3Fx')=='2'
  print('fft',p.locator('#audioViz i').count(),counts,errors)
  assert p.locator('#audioViz i').count()==16
  assert p.locator('#aLevel').text_content()=='34'
  assert not errors,errors
  p.close()
