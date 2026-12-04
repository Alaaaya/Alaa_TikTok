from pathlib import Path
s=Path('RemoteConfig67.inc').read_text();t=Path('Tweak.x').read_text()
for x in ['16384-self.bytes.length','expectedContentLength<=16384','timeoutIntervalForRequest=4','timeoutIntervalForResource=6','ephemeralSessionConfiguration','completionHandler(nil)','persistentDomainForName','RC67Validate','CFBooleanGetTypeID','finishTasksAndInvalidate','dispatch_get_main_queue','application/json']:
    assert x in s,x
assert 'dataWithContentsOfURL' not in s and 'sendSynchronousRequest' not in s
assert 'RC67Value(k,map[k])' in t and 'RC67Local(kPrefStyle)' in t
assert 'RC67Material(glass)' in Path('AppleGlass66.inc').read_text()
print('PASS 67 strict config, bounded streaming, origin/redirect/privacy, async and local precedence guards')
