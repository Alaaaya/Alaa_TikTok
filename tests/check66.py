from pathlib import Path
s=Path('AppleGlass66.inc').read_text();t=Path('Tweak.x').read_text();i=Path('InterfaceStyle.inc').read_text()
for token in ['TTKTabBarButton','AWETabBarPlusButton','buttons.count!=5','AG66Restore','AG66Busy','UIBlurEffectStyleSystemChromeMaterial','UIGlassEffect','effectWithStyle:','iOS 26.0','AG66Save','weakToStrongObjectsMapTable']:
 assert token in s,token
for bad in ['addTarget:','sendActionsForControlEvents:','addGestureRecognizer:','setText:','setImage:','timerWithTimeInterval','CADisplayLink']:
 assert bad not in s,bad
assert '%hook TTKTabBar\n- (void)layoutSubviews { AG66Restore((UIView *)self); %orig; AG66Apply((UIView *)self); }' in t
assert 'JK59Dock(v,al && !(TTGEnabled() && TTGStyle()==0))' in i
assert 'TTKFakeTabBar' in t[t.index('- (void)ttg_applyGlass {'):][:900]
assert 'AG66Apply(v)' in i
print('PASS Apple native glass source guards, observed real controls, reversible ownership, fake-bar exclusion, no synthetic taps')
