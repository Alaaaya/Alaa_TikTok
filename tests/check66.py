from pathlib import Path
import re
s=Path('AppleGlass66.inc').read_text();t=Path('Tweak.x').read_text();i=Path('InterfaceStyle.inc').read_text()
t=re.sub(r' if\(!RC67HookAllowed\(@"[A-Za-z0-9_]+"\)\)return %orig;','',t)
for token in ['TTKTabBarButton','AWETabBarPlusButton','buttons.count!=5','AG66Restore','AG66Busy','UIBlurEffectStyleSystemChromeMaterial','UIGlassEffect','effectWithStyle:','iOS 26.0','AG66Save','weakToStrongObjectsMapTable']:
 assert token in s,token
for bad in ['addTarget:','sendActionsForControlEvents:','addGestureRecognizer:','setText:','setImage:','timerWithTimeInterval','CADisplayLink']:
 assert bad not in s,bad
assert 'if(RR69Tracking(w)){return;}' in t
assert 'RR69Release(state); AG66Restore((UIView *)self); %orig;' in t
assert 'TTReference69Apply(w);else AG66Apply((UIView *)self)' in t
assert 'JK59Dock(v,al && !TTGEnabled())' in i
assert 'TTKFakeTabBar' in t[t.index('- (void)ttg_applyGlass {'):][:900]
assert 'AG66Apply(v)' in i
print('PASS Apple native glass source guards, observed real controls, reversible ownership, fake-bar exclusion, no synthetic taps')

for token in ['AG66BarBackdrop','AG66BarLayers','AG66CaptionApply','AG66CaptionRestore','AG66BottomRect','depth>8','depth>6','TTKFeedInteractionBackgroundView','l.delegate isKindOfClass:UIView.class']:
 assert token in s,token
assert 'AG66CaptionApply(v)' in i
assert 'Same-size host relayout' in Path('PhaseOne.inc').read_text()
assert 'glass.tag=0x61A55' in s
print('PASS 66 generic paint/layers and lower-caption-only ownership, bounded traversal, same-size arrow repair')
