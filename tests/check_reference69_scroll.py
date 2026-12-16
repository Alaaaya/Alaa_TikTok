# 70 Reels v2 source guards (replaces the 69 three-mode guards).
from pathlib import Path
s=Path('Reference69.inc').read_text();settings=Path('TikDogSettings69.inc').read_text();t=Path('Tweak.x').read_text()
fixture=Path('tests/ReelsV2Smoke.m').read_text()
# Five scroll modes, strict integral NSNumber preferences, two backgrounds.
assert 'RR69ScrollNone=0, RR69ScrollLight=1, RR69ScrollCircle=2, RR69ScrollHide=3, RR69ScrollFade=4' in s
assert 'CFBooleanGetTypeID()' in s and 'number!=floor(number)' in s
assert '@[@"افتراضي",@"تصغير خفيف",@"زر واحد",@"إخفاء",@"شفاف"]' in s
assert '@[@"Default",@"Slight shrink",@"Single button",@"Hide",@"Transparent"]' in s
assert '@[@"زجاج",@"لون ثابت"]' in s and '@[@"Glass",@"Solid"]' in s
assert '@"الشريط عند التمرير"' in settings and '@"خلفية الشريط"' in settings and '@"Bar on scroll"' in settings and '@"Bar background"' in settings
assert 'UISemanticContentAttributeForceLeftToRight' in settings and 'effectiveUserInterfaceLayoutDirection' in settings
# 1. Physical LTR: forced attribute, layer placement, external frame writes ignored.
assert 'RR69_PHYSICAL_LTR' in s and 'v.layer.position=p' in s and 'effectiveUserInterfaceLayoutDirection{return UIUserInterfaceLayoutDirectionLeftToRight;}' in s
# 2. Tabs by identity, never by x position.
assert 'origin.x compare' not in s and 'sortUsingComparator' not in s
assert '@"identity"' in s and '@"fake-bar-title"' in s and '@"subview-order"' in s
# 3/4. Natives masked (not removed), all rails and discs, native bar, fake bar.
assert 'rr69.mask' in s and '@"TTKFeedRightInteractionStackView",@"AWEPlayInteractionMusicView"' in s and '@"TTKFakeTabBar"' in s
# 5. Legacy stretch gated, no unclip under Reels v2.
assert 'if (!RR69LegacyStretchAllowed()) return;' in t and 'RR69WideEnough(f)' in t
# Glass, haptic, double tap, scroll hook.
assert '@available(iOS 26.0,*)' in s and 'UIGlassEffect' in s and 'interactive' in s and 'UIBlurEffectStyleSystemUltraThinMaterialDark' in s
assert 'UIImpactFeedbackStyleLight' in s and 'lastHomeTap<.35' in s
assert 'CGPoint previous=self.contentOffset;' in t and 'RR69Scroll(self,previous)' in t
assert 'usingSpringWithDamping' in s and 'scheduledTimer' not in s
assert 'CGRectMake(22*k,H-82*k,W-44*k,60*k)' in s and 'CGRectMake(385*k,railTop,29*k,375*k)' in s and 'H-111*k' in s
# Menu: original long-press panel or hidden, never the share sheet. Crisp white icons.
assert 'RR69FireLongPress' in s and '@"native-longpress"' in s and '@"hidden"' in s and 'reelsv2 menu=' in s
assert '(more?:share)' not in s and 'UIImageRenderingModeAlwaysOriginal' in s and 'RR69RailCircleEffect' in s
for proof in ['menu opens TikTok','menu hidden without a native long-press','rail icons solid white','bar order physical LTR','side rail on the right','opens native','Default: fixed, no motion','Slight shrink','Single button','Hide: bar slides down','Transparent: alpha 0.3','double-tap Home','Solid background','5 localized options','settings forced LTR','unknown tab labels still map']:
    assert proof in fixture,proof
print('PASS 70 Reels v2 five-mode config, physical LTR, identity tabs, masked natives, gated legacy stretch, glass/haptic/double-tap, fixture proofs')

# Real feed regression: no drag-flag spoof, no feed class name, no delegate theft.
assert 's.trackedPager!=scroll' in s
assert 'forKeyPath:@"contentOffset"' in s and 'forKeyPath:@"bounds"' in s
assert '[scroll.panGestureRecognizer addTarget:self action:@selector(pan:)]' in s
assert 'NSRunLoopCommonModes' in s and 'CADisplayLink' in s
assert '[s.feedObserver stop];s.feedObserver=nil;' in s
assert 'UIApplicationDidEnterBackgroundNotification' in s
assert 'FixtureVerticalPager' in fixture and '- (BOOL)isDragging{return NO;}' in fixture
assert '[super setBounds:b]' in fixture
print('PASS real-pager observation, setter bypass, false dragging, lifecycle and display-link guards')
