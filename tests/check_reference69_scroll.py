from pathlib import Path
s=Path('Reference69.inc').read_text();settings=Path('TikDogSettings69.inc').read_text();fixture=Path('tests/Reference69Smoke.m').read_text();t=Path('Tweak.x').read_text()
assert 'RR69ScrollNone=0, RR69ScrollLight=1, RR69ScrollCircle=2' in s
assert 'isKindOfClass:NSNumber.class' in s and 'CFBooleanGetTypeID()' in s
assert 'number==1?RR69ScrollLight:(number==2?RR69ScrollCircle:RR69ScrollNone)' in s
assert 'integerForKey:RR69ScrollModeKey' not in s
assert '@[@"افتراضي",@"تقليص خفيف",@"زر واحد"]' in settings
assert '@"الشريط عند التمرير"' in settings and 'UISegmentedControl *scrollPicker' in settings
assert settings.count('UISwitch *')==2  # Existing master property and existing master action only.
assert 'minimizeOnScroll' not in settings
assert 'CGPoint previous=self.contentOffset;' in t and 'RR69Scroll(self,previous)' in t
assert 's.minimized=dy>0' in s and 'CGRectGetMaxX(full)-56' in s and ',56,56)' in s
assert 'setImage:selected.currentImage' in s and 'tab.accessibilityElementsHidden=circle' in s
assert 'if(s.tracking)return;' in s and 'self.outstanding.count' in s
assert '[s.expandButton addTarget:expandTarget action:@selector(expand)' in s
assert 'RR69ScrollLight&&s.collapsed?CGAffineTransformMakeScale(.84,.84)' in s
assert 'scrollGeneration!=generation' in s
for gate in ['fabs(dy)<=fabs(dx)','contentSize.height<=scroll.bounds.size.height','v!=scroll&&[v isKindOfClass:UIScrollView.class]','@"comment"','@"reply"','@"horizontal"']:
    assert gate in s,gate
for proof in ['default scrolling has NO effect','all modes survive independent relaunch','malformed scroll preference','56pt circle','only selected tab icon','never activates native tab','second held finger','nested scrolling ignored','horizontal motion ignored','comments ignored']:
    assert proof in fixture,proof
assert 'scheduledTimer' not in s and 'scheduledTimer' not in settings
print('PASS 69 three-mode strict default-none config, independent picker, event-driven feed direction, selected circle, legacy .84 and native fixtures')

# Interrupted light-mode animations must not disable the newly shown circle.
assert s.count('UIViewAnimationOptionAllowUserInteraction|UIViewAnimationOptionBeginFromCurrentState') == 2
assert 'Assert(circleHit==circle,' in fixture

# UIKit owns recognizer ordering. Held-circle proof must select our observer.
assert 'observer=circle.gestureRecognizers.firstObject' not in fixture
assert '69 circle passive touch observer exists' in fixture
assert '69 held circle production observer tracks fingers' in fixture
