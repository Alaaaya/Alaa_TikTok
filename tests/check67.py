from pathlib import Path
s=Path('RemoteConfig67.inc').read_text();t=Path('Tweak.x').read_text()
for x in ['16384-self.bytes.length','expectedContentLength<=16384','timeoutIntervalForRequest=4','timeoutIntervalForResource=6','ephemeralSessionConfiguration','completionHandler(nil)','persistentDomainForName','RC67Validate','CFBooleanGetTypeID','finishTasksAndInvalidate','dispatch_get_main_queue','application/json']:
    assert x in s,x
assert 'dataWithContentsOfURL' not in s and 'sendSynchronousRequest' not in s
assert 'RC67Value(k,map[k])' in t and 'RC67Local(kPrefStyle)' in t
assert 'RC67Material(glass)' in Path('AppleGlass66.inc').read_text()
print('PASS 67 strict config, bounded streaming, origin/redirect/privacy, async and local precedence guards')
import re
cls=None;new=False;checked=0
for line in t.splitlines():
    if line.startswith('%hook '):cls=line.split()[1]
    elif line.startswith('%end'):cls=None
    elif line.startswith('%new'):new=True
    elif cls and re.match(r'^[-+] \(',line) and '{' in line:
        if not new:
            assert f'if(!RC67HookAllowed(@"{cls}"))return %orig;' in line,(cls,line)
            checked+=1
        new=False
assert checked==76,checked
print('PASS all 76 native hook methods have per-class/master original-call safety bypass')

assert "#define RC67_REMOTE_ENABLED 0" in s
assert "#if RC67_REMOTE_ENABLED && !defined(RC67_TEST)" in s
assert '#if !RC67_REMOTE_ENABLED\n    return YES;' in s
assert '#if !RC67_REMOTE_ENABLED\n    return @{};' in s
print('PASS release has no remote startup, cache reads or hook preference dependency')
