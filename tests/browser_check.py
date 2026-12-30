from pathlib import Path
from threading import Thread
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from functools import partial
from playwright.sync_api import sync_playwright, expect
import os

root=Path(__file__).resolve().parents[1]/'demo'
server=ThreadingHTTPServer(('127.0.0.1',0),partial(SimpleHTTPRequestHandler,directory=str(root)))
Thread(target=server.serve_forever,daemon=True).start()
url=f'http://127.0.0.1:{server.server_port}/'
with sync_playwright() as pw:
    b=pw.chromium.launch(args=['--no-sandbox'])
    page=b.new_page(viewport={'width':1280,'height':900},reduced_motion='reduce')
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    page.goto(url)
    expect(page.locator('#dda-count')).to_have_text('50')
    expect(page.locator('#mid-count')).to_have_text('50')
    page.get_by_role('button',name='Vertical').click()
    expect(page.locator('#dda-count')).to_have_text('51')
    expect(page.locator('#mid-count')).to_have_text('51')
    expect(page.locator('#shared-count')).to_have_text('51')
    page.get_by_role('button',name='Single point').click()
    expect(page.locator('#dda-count')).to_have_text('1')
    page.get_by_role('button',name='Reset').click()
    page.locator('#x1').fill('0');page.locator('#y1').fill('0')
    page.locator('#x2').fill('4');page.locator('#y2').fill('0')
    page.get_by_role('button',name='Plot line').click()
    expect(page.locator('#dda-count')).to_have_text('5')
    page.locator('#mode').select_option('house')
    expect(page.locator('#mode-label')).to_have_text('HOUSE')
    expect(page.locator('#play')).to_be_disabled()
    # Check pixels from the actual canvas, not merely DOM text.
    roof=page.locator('#plot').evaluate("(c)=>Array.from(c.getContext('2d').getImageData(300,200,1,1).data)")
    assert roof==[181,48,59,255],roof
    page.get_by_role('button',name='Reset').click()
    page.locator('#step').fill('2')
    expect(page.locator('#step-value')).to_have_text('2 / 50')
    page.get_by_role('button',name='Animate from start').click()
    expect(page.locator('#step-value')).to_have_text('50 / 50')
    page.get_by_role('button',name='Reset').click()
    # Set endpoints in the visible canvas using relative coordinates.
    rect=page.locator('#plot').bounding_box()
    page.locator('#plot').click(position={'x':rect['width']*.2,'y':rect['height']*.75})
    page.locator('#plot').click(position={'x':rect['width']*.8,'y':rect['height']*.25})
    assert page.locator('#x1').input_value()!=page.locator('#x2').input_value()
    for width in (320,390,768,1280,1920):
        page.set_viewport_size({'width':width,'height':900})
        assert page.evaluate('document.documentElement.scrollWidth <= innerWidth'),width
    assert not errors,errors
    if os.environ.get('RASTER_SCREENSHOT'):
        page.set_viewport_size({'width':1280,'height':900})
        page.get_by_role('button',name='Reset').click()
        page.screenshot(path=os.environ['RASTER_SCREENSHOT'],full_page=True)
    b.close()
server.shutdown()
print('Browser interaction, controls, Canvas pixels, reduced-motion, and responsive layouts passed.')
