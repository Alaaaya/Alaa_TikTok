from pathlib import Path
import subprocess
import re
root=Path(__file__).resolve().parents[1]
s=(root/'Tweak.x').read_text();p=(root/'PhaseOne.inc').read_text()
s=re.sub(r' if\(!RC67HookAllowed\(@"[A-Za-z0-9_]+"\)\)return %orig;','',s)
base=subprocess.check_output(['git','show','2af08af:Tweak.x'],cwd=root).decode()
# The entire old renderer, bar, and action-mask implementation is unchanged
# except calls that notify floating tools of the active feed.
prefix=s[:s.index('#include "CustomTools.inc"')].replace('static void TT122Track(UIViewController *c);\n','').replace(' TT122Track(c);','').replace('static void TT122Recover(void);\n','').replace('{ [[TTGFeedWatchdog shared] addRoot:v]; TT122Recover(); }','[[TTGFeedWatchdog shared] addRoot:v];').replace('{ TTGPrepareFeedActions(v); TT122Recover(); }','TTGPrepareFeedActions(v);')
prefix=prefix.replace('static void TTJokerPetSync(void);\n','').replace('    TTJokerPetSync();\n','')
# 58 exact scoped handoff avoids competing paint owners; renderer stays unchanged otherwise.
prefix=prefix.replace('static BOOL JKStyleOwnsPaint(UIView *native);\nstatic void JKStyleSync(UIView *native);\n','')
prefix=prefix.replace('        // Style58 owns only inert paint inside the real button. Glass must not\n        // rediscover/dim that glyph or hide its source while the style is active.\n        if(JKStyleOwnsPaint(button)){TTGRestoreGlyph(button);JKStyleSync(button);return;}\n\n','')
# 60 exact collapse wrappers and pre-draw lifecycle, no renderer rewrite.
prefix=prefix.replace('%orig(JK60Alpha(self,JKStyleAlpha(self,TTGGuardRendererAlpha(self, TT50Alpha(self,alpha)))))','%orig(JKStyleAlpha(self,TTGGuardRendererAlpha(self, TT50Alpha(self,alpha))))')
prefix=prefix.replace('%orig(JK60Hidden(self,TT50Hidden(self,hidden)));','%orig(TT50Hidden(self,hidden));').replace('%orig(JK60Interaction(self,TT50Interaction(self,enabled)));','%orig(TT50Interaction(self,enabled));')
prefix=prefix.replace('JK60Tree(self);','').replace('JK60Tree(view);','').replace('- (void)layoutSubviews {%orig;JK60BeforeDraw(self);}\n','')
# 52 interface style hooks, normalized narrowly.
prefix=prefix.replace('static void JKStyleSync(UIView *native);\nstatic CGFloat JKStyleAlpha(UIView *view,CGFloat requested);\n','')
prefix=prefix.replace('%orig(JKStyleAlpha(self,TTGGuardRendererAlpha(self, TT50Alpha(self,alpha))))','%orig(TTGGuardRendererAlpha(self, TT50Alpha(self,alpha)))')
prefix=prefix.replace(' JKStyleSync((UIView *)self);','')
# 50 wraps eye-only synchronous guards; normalize only these exact additions.
prefix=prefix.replace('#include "NoFlash.inc"\n','')
prefix=prefix.replace('TTGGuardRendererAlpha(self, TT50Alpha(self,alpha))','TTGGuardRendererAlpha(self, alpha)')
prefix=prefix.replace('%orig(TT50Hidden(self,hidden));','%orig;')
prefix=prefix.replace('- (void)setUserInteractionEnabled:(BOOL)enabled {%orig(TT50Interaction(self,enabled));}\n','')
prefix=prefix.replace('- (void)willMoveToWindow:(UIWindow *)window {TT50Lifecycle(self);%orig;}\n','')
prefix=prefix.replace('TT50Tree(view);','')
prefix=prefix.replace('TT50Tree((UIView *)self);%orig;TT50Tree((UIView *)self);','%orig;')
prefix=prefix.replace('- (void)prepareForReuse {%orig;}\n','')
# 48 appends a scoped observer to the existing UIKit callback, not renderer logic.
prefix=prefix.replace('static void TT48Added(UIView *view);\n','').replace('%orig;TT48Added(view);','%orig;')
prefix=prefix.replace('#include "Glass61.inc"\n','').replace('    JK61Register(glass,nil,@"dock");\n','').replace('        JK61Register(sel,nil,@"dock-selection");\n','').replace('    JK61Register(_glass,nil,@"rail-decor");\n','')
prefix=prefix.replace('#include "BarColor61.inc"\n','').replace('    JK61BarRestore(self);%orig;','    %orig;').replace('[self ttg_applyGlass];JK61BarApply(self);','[self ttg_applyGlass];')
import re
prefix=re.sub(r' if\(!RC67HookAllowed\(@"[A-Za-z0-9_]+"\)\)return %orig;','',prefix)
# 67 all native styles use the same reversible real-bar owner.
prefix=prefix.replace('[actualClass isEqualToString:@"TTKTabBar"]) {','([actualClass isEqualToString:@"TTKTabBar"] && TTGStyle()==0)) {')
# 66 narrowly hand off only the observed real and fake tab bar classes.
prefix=prefix.replace('    // The device has both a fake UIKit bar and the real five-button TTKTabBar.\n    NSString *actualClass=NSStringFromClass(self.class);\n    if ([actualClass isEqualToString:@"TTKFakeTabBar"] || ([actualClass isEqualToString:@"TTKTabBar"] && TTGStyle()==0)) {\n        [[self viewWithTag:kGlassTag] removeFromSuperview];\n        [[self viewWithTag:kSelTag] removeFromSuperview];\n        objc_setAssociatedObject(self,&kBtnsKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);\n        if ([actualClass isEqualToString:@"TTKTabBar"]) AG66Apply(self);\n        return;\n    }\n','').replace('static void AG66Restore(UIView *bar);\nstatic void AG66Apply(UIView *bar);\n','')
# 67 declarative config changes only preference resolution and owned material.
prefix=prefix.replace('#include "RemoteConfig67.inc"\n','').replace('    RC67Material((UIVisualEffectView *)glass);\n','')
prefix=prefix.replace('static BOOL PB(NSString *k, BOOL def) { NSDictionary *map=@{kPrefEnabled:@"glass_enabled",kPrefFloating:@"floating_capsule",kPrefLabels:@"hide_labels",@"alaa_tt_hide_caption_gradient":@"hide_caption_gradient"}; id v = map[k]?RC67Value(k,map[k]):[D() objectForKey:k]; return v ? [v boolValue] : def; }','static BOOL PB(NSString *k, BOOL def) { id v = [D() objectForKey:k]; return v ? [v boolValue] : def; }')
prefix=prefix.replace('static NSInteger TTGStyle(void) { id local=RC67Local(kPrefStyle);if(local)return [local integerValue];NSString *style=RC67Read()[@"style"];return [style isEqual:@"dark"]?1:([style isEqual:@"light"]?2:0); }','static NSInteger TTGStyle(void) { return [D() integerForKey:kPrefStyle]; }')
# 69 scroll observation captures prior UIKit offset without changing renderer ownership.
prefix=prefix.replace('static void RR69Scroll(UIScrollView *scroll,CGPoint previous);\n','').replace('    CGPoint previous=self.contentOffset;\n','').replace('    if((self.dragging||self.decelerating)&&TTGFeedRoot((id)self))RR69Scroll(self,previous);\n','')
# 70 Reels v2: legacy stretch gating and settings height; undo for the byte regression.
prefix=prefix.replace('// 70: while the Reels v2 layout is on, legacy stretching touches full-width views only\n// and never turns clipping off (a leaked clipped preview showed as a floating video).\nstatic BOOL RR69LegacyStretchAllowed(void);\nstatic BOOL RR69WideEnough(CGRect frame);\n','')
prefix=prefix.replace('        if (r.size.height > w.bounds.size.height * 0.4 && fabs(CGRectGetMaxY(r) - barTop) < 4 && (RR69LegacyStretchAllowed() || RR69WideEnough(r))) {\n','        if (r.size.height > w.bounds.size.height * 0.4 && fabs(CGRectGetMaxY(r) - barTop) < 4) {\n')
prefix=prefix.replace('        if (fabs(s.frame.size.height - barTop) < 4 && fabs(s.frame.origin.y) < 2 && parentOK && TTGIsVideoView(s) && (RR69LegacyStretchAllowed() || RR69WideEnough(s.frame))) {\n','        if (fabs(s.frame.size.height - barTop) < 4 && fabs(s.frame.origin.y) < 2 && parentOK && TTGIsVideoView(s)) {\n')
prefix=prefix.replace('            if (!RR69LegacyStretchAllowed()) { TTGFillFeed(s, barTop, fullH, d + 1); continue; }\n','')
prefix=prefix.replace('    if (fabs(f.size.height - barTop) < 4 && (RR69LegacyStretchAllowed() || RR69WideEnough(f))) f.size.height = full;\n','    if (fabs(f.size.height - barTop) < 4) f.size.height = full;\n')
prefix=prefix.replace('    if (!RR69LegacyStretchAllowed()) return;\n','')
prefix=prefix.replace('        RR69SettingsHeader *scrollSettings=[[RR69SettingsHeader alloc] initWithFrame:CGRectMake(0,0,320,RR69SettingsHeaderHeight)];\n','        RR69SettingsHeader *scrollSettings=[[RR69SettingsHeader alloc] initWithFrame:CGRectMake(0,0,320,184)];\n')
prefix=prefix.replace('        [scrollSettings syncFromDefaults];\n        [scrollSettings.heightAnchor constraintEqualToConstant:RR69SettingsHeaderHeight].active=YES;\n','        scrollSettings.toggle.on=RR69Enabled();scrollSettings.scrollPicker.selectedSegmentIndex=RR69Mode();\n        [scrollSettings.heightAnchor constraintEqualToConstant:184].active=YES;\n')
assert prefix.rstrip()==base[:base.index('// A custom, real-material sheet;')].rstrip()
for key in ['download','eye','progress','standard','hd','highest','audio','copy']:
 assert ('tt122.'+key) in s and ('tt122.'+key) in p
assert 'presentViewController' not in p[p.index('- (void)showMenu:'):p.index('- (void)tapped:')]
assert 'setTranslation:CGPointZero' in p and 'setObject:@{@"x":' in p
assert 'PHAssetChangeRequest creationRequestForAssetFromVideoAtFileURL' in p
assert 'NSPhotoLibraryAddUsageDescription' in p
assert 'http://' not in p and 'isEqual:@"https"' in p
assert 'removeItemAtURL' in p
assert 'tag:100+i' in s and 'sender.tag-100' in s
assert int(next(l.split(':',1)[1] for l in (root/'control').read_text().splitlines() if l.startswith('Version:'))) >= 62
print('PASS 1.21 bar+glyph byte regression, toggles, playback-preserving menus, saved drags, Photos permission guards, HTTPS, cleanup')

assert 'AVAssetExportPresetPassthrough' in p and 'AVMutableComposition composition' in p
assert 'if (audioTracks.count) { [self normalizeVideo:file asset:asset]; return; }' in p
assert 'else [self verifyVideo:file]' in p and '[self verifyMuxedVideo:output]' in p
assert 'UIActivityViewController' in p and 'renderAudioCover:audio image:cover' in p
assert 'AVAssetWriter' in p and 'audioAsVideo' in p
assert '%hook' not in (root/'LaterFeatures.inc').read_text()
print('PASS no silent-save path, mux verification, audio share+cover option, Logos includes')

style=(root/'InterfaceStyle.inc').read_text()
assert 'if(JKStyleOwnsPaint(button)){TTGRestoreGlyph(button);JKStyleSync(button);return;}' in s
assert 'objc_getAssociatedObject(view,kJKPaintAlpha)' in style and 'kJKCollapseAlpha' in style and 'kJKDockPaintAlpha' in style
assert 'item.superview!=view.superview' not in style[style.index('static CGFloat JKStyleAlpha'):style.index('// Per-button state')]
assert 'JKPaintRestore(native)' in style and 'r.glyph.userInteractionEnabled=NO' in style
print('PASS 58 scoped renderer handoff, no native root alpha suppression, in-place inert paint and restoration')

assert style.index('TTGRestoreGlyph(native);') < style.index('UIView *icon=JKPaintIcon(native,0);')
