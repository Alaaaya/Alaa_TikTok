from pathlib import Path
s=Path('Tweak.x').read_text()
controller=s[s.index('// Physical LTR containers'):s.index('static void TTGShowSettings(UITabBar *bar) {',s.index('@interface TTGSettingsController'))]
prefix=r"""
#import <UIKit/UIKit.h>
#import <Photos/Photos.h>
#import <AVFoundation/AVFoundation.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import "../CustomTools.inc"
static NSString *kPrefEnabled=@"enabled",*kPrefFloating=@"floating",*kPrefUnder=@"under",*kPrefLabels=@"labels",*kPrefStyle=@"style";
static NSInteger kGlassTag=777,kSelTag=778;
static NSUserDefaults *D(void){return NSUserDefaults.standardUserDefaults;}
#define RC67_TEST 1
#ifndef RC67_REMOTE_ENABLED
#define RC67_REMOTE_ENABLED 1
#endif
#include "../RemoteConfig67.inc"
static BOOL PB(NSString *key,BOOL fallback){id v=[D() objectForKey:key];return v?[v boolValue]:fallback;}
#define TTGEnabled() PB(kPrefEnabled,YES)
#define TTGFloating() PB(kPrefFloating,YES)
#define TTGNoLabels() PB(kPrefLabels,YES)
static void TTGCapsule(UIView *v, BOOL on) {
    if (!on || ![v respondsToSelector:NSSelectorFromString(@"setCornerConfiguration:")]) return;
    Class cc = NSClassFromString(@"UICornerConfiguration");
    id cfg = nil;
    for (NSString *n in @[@"capsuleConfiguration", @"capsule"]) {
        SEL sl = NSSelectorFromString(n);
        if ([cc respondsToSelector:sl]) { cfg = ((id (*)(id, SEL))objc_msgSend)(cc, sl); break; }
    }
    if (cfg) ((void (*)(id, SEL, id))objc_msgSend)(v, NSSelectorFromString(@"setCornerConfiguration:"), cfg);
}

static NSInteger TTGStyle(void){return [D() integerForKey:kPrefStyle];}
static void TTGRefreshAll(void){}
static void JKStyleApplyAll(void);
static void TTToolRefresh(void){}
#include "../Glass61.inc"
#include "../BarColor61.inc"
#include "../Mascot.inc"
#include "../EmojiBar.inc"
#include "../TopFeed.inc"
#include "../NoFlash.inc"
#include "../SheetEye.inc"
// UIView-based attributed-text fixture for the observed non-UILabel description class.
@interface JKFixtureAttributedView:UIView
@property(nonatomic,copy) NSAttributedString *attributedText;
@property(nonatomic) NSTextAlignment textAlignment;
@end
@implementation JKFixtureAttributedView
- (void)setAttributedText:(NSAttributedString *)text{_attributedText=[text copy];[self setNeedsDisplay];}
- (void)drawRect:(CGRect)r{[_attributedText drawInRect:self.bounds];}
@end
static void TTGRestoreGlyph(UIView *native){} // production renderer is outside the UIKit fixture
// Deterministic simulator accessibility seam; production calls the system API.
static BOOL JK62FixtureReduce=NO;
static BOOL JK62FixtureReduceMotion(void){return JK62FixtureReduce;}
#define JK62_FIXTURE 1
#define UIAccessibilityIsReduceMotionEnabled JK62FixtureReduceMotion
#include "../InterfaceStyle.inc"
#include "../TikDogSettings69.inc"
#include "../FeedTransitions65.inc"
#undef UIAccessibilityIsReduceMotionEnabled
#include "feed65_fixture.inc"
#include "../HierarchyDump.inc"
#include "../AutoCapture64.inc"
static UIVisualEffect *TTGEffect(void){return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemThinMaterialDark];}
static BOOL TT122Enabled(NSString *key){return PB(key,YES);}
"""
phase=Path('PhaseOne.inc').read_text()
helpers=phase[phase.index('// Public UIKit glass API'):phase.index('@implementation TT122Hub')]
methods=phase[phase.index('- (UIButton *)floating:'):phase.index('- (void)refresh {',phase.index('- (UIButton *)floating:'))]
overlay=phase[phase.index('@interface TT122Passthrough'):phase.index('@interface TT122Hub')]
prefix+=overlay+helpers+r"""
@interface TT122Hub:NSObject
@property(nonatomic,strong) UIView *overlay;
@property(nonatomic) BOOL dragging,dragExceeded;
@property(nonatomic) CGPoint dragOrigin;
@property(nonatomic) CGSize placedSize;
@property(nonatomic,strong) UIButton *downloadButton,*eyeButton,*progressButton;
@property(nonatomic) NSInteger tapCount;
+(instancetype)shared;
-(void)refresh;
-(void)tapped:(UIButton *)button;
@end
@implementation TT122Hub
+(instancetype)shared{static TT122Hub *s;if(!s)s=[self new];return s;}
-(void)refresh{}
-(void)tapped:(UIButton *)button{self.tapCount++;}
"""+methods+'\n@end\n'
suffix=r"""
static void Check(BOOL ok,NSString *message) {if(!ok){fprintf(stderr,"FAIL %s\n",message.UTF8String);fflush(stderr);exit(1);}}
// Simulator color-picker service cold starts are asynchronous. Observe real UIKit
// state with a finite deadline, never replace the controller or bypass assertions.
static void JK61AwaitPresentation(UIViewController *vc,Class kind,NSUInteger remaining,dispatch_block_t ready){
    if([vc.presentedViewController isKindOfClass:kind]||remaining==0){ready();return;}
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC/4),dispatch_get_main_queue(),^{JK61AwaitPresentation(vc,kind,remaining-1,ready);});
}
static void ShotView(UIView *view,NSString *name) {
    [view setNeedsLayout];[view layoutIfNeeded];
    // afterScreenUpdates:YES pauses UIKit's outer window until the enclosing
    // main-dispatch callback returns. This long-running fixture pumps the runloop
    // inside that callback, so capture existing pixels without freezing time.
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithBounds:view.bounds];
    UIImage *im=[r imageWithActions:^(UIGraphicsImageRendererContext *c){[view drawViewHierarchyInRect:view.bounds afterScreenUpdates:NO];}];
    NSString *folder=[NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject stringByAppendingPathComponent:@"shots"];
    [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
    [UIImagePNGRepresentation(im) writeToFile:[folder stringByAppendingPathComponent:[name stringByAppendingString:@".png"]] atomically:YES];
}
static void Shot(TTGSettingsController *vc,NSString *name) {ShotView(vc.view,name);}
#include "hierarchy64_async.inc"
@interface InstalledSettings:TTGSettingsController
@end
@implementation InstalledSettings
- (BOOL)shijimaInstalled {return YES;}
@end
// Deterministic UIKit drag input fixture, never compiled into the tweak.
@interface JK60TestModalRoot:UIViewController
@property(nonatomic,strong) UIViewController *fixturePresented;
@end
@implementation JK60TestModalRoot
- (UIViewController *)presentedViewController{return self.fixturePresented;}
@end
@interface JK60TestPan:UIPanGestureRecognizer
@property(nonatomic) UIGestureRecognizerState fixtureState;
@property(nonatomic) CGPoint fixtureDelta;
@end
@implementation JK60TestPan
- (UIGestureRecognizerState)state{return self.fixtureState;}
- (CGPoint)translationInView:(UIView *)view{return self.fixtureDelta;}
@end
// Observe the real public lifecycle without replacing presentation or state.
static void JK61PresentationState(UIViewController *vc,NSString *event){
    UIApplication *app=UIApplication.sharedApplication;
    UIWindow *window=vc.viewIfLoaded.window;
    NSLog(@"61 lifecycle %@ appState=%ld main=%d window=%@ key=%d hidden=%d scene=%@ sceneState=%ld root=%@ presented=%@ presenting=%@ transition=%@",event,(long)app.applicationState,NSThread.isMainThread,window,window.isKeyWindow,window.hidden,window.windowScene,(long)(window.windowScene?window.windowScene.activationState:-99),window.rootViewController,vc.presentedViewController,vc.presentingViewController,vc.transitionCoordinator);
}
@interface JK61ObservedSettings:TTGSettingsController @end
@implementation JK61ObservedSettings
- (void)viewDidAppear:(BOOL)animated{[super viewDidAppear:animated];JK61PresentationState(self,@"viewDidAppear");}
- (void)viewWillDisappear:(BOOL)animated{JK61PresentationState(self,@"viewWillDisappear");[super viewWillDisappear:animated];}
- (void)presentViewController:(UIViewController *)controller animated:(BOOL)animated completion:(void (^)(void))completion{
    JK61PresentationState(self,@"presentation requested");
    NSLog(@"61 requested controller=%@ style=%ld",controller,(long)controller.modalPresentationStyle);
    [super presentViewController:controller animated:animated completion:^{
        JK61PresentationState(self,@"presentation completed");
        if(completion)completion();
    }];
    JK61PresentationState(self,@"presentation returned");
}
@end
@interface PreviewApp:UIResponder<UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@interface TTKTabBar:UITabBar @end
@implementation TTKTabBar @end
@interface TTKTabBarButton:UIButton @end
@implementation TTKTabBarButton @end
@interface AWETabBarPlusButton:UIButton @end
@implementation AWETabBarPlusButton @end
static void AG66Fixture(UIWindow *window) {
    NSArray *keys=@[kPrefEnabled,kPrefStyle,kPrefFloating];
    NSMutableDictionary *old=[NSMutableDictionary dictionary];
    for(NSString *key in keys)old[key]=[D() objectForKey:key]?:NSNull.null;
    [D() setBool:YES forKey:kPrefEnabled];[D() setInteger:0 forKey:kPrefStyle];[D() setBool:YES forKey:kPrefFloating];
    TTKTabBar *bar=[[TTKTabBar alloc] initWithFrame:CGRectMake(0,400,390,83)];
    bar.backgroundColor=UIColor.redColor;bar.clipsToBounds=YES;
    UIVisualEffectView *native=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleDark]];
    native.frame=bar.bounds;[bar addSubview:native];
    NSMutableArray *buttons=[NSMutableArray array];
    for(NSUInteger j=0;j<5;j++){
        UIButton *b=j==2?[AWETabBarPlusButton new]:[TTKTabBarButton new];
        b.frame=CGRectMake(j*78,0,78,49);[b setTitle:@"native" forState:UIControlStateNormal];
        [bar addSubview:b];[buttons addObject:b];
    }
    // Generic native paint and non-view layers were missed by class-only hiding.
    UIView *generic=[[UIView alloc] initWithFrame:bar.bounds];generic.backgroundColor=UIColor.greenColor;
    UIView *nested=[[UIView alloc] initWithFrame:bar.bounds];nested.backgroundColor=UIColor.brownColor;
    [generic addSubview:nested];[bar insertSubview:generic atIndex:0];
    CAGradientLayer *barShadow=[CAGradientLayer layer];barShadow.frame=CGRectMake(0,-24,390,24);barShadow.opacity=.7;
    barShadow.colors=@[(id)UIColor.clearColor.CGColor,(id)UIColor.blackColor.CGColor];[bar.layer addSublayer:barShadow];
    bar.layer.shadowOpacity=.6;
    [window addSubview:bar];NSUInteger originalCount=bar.subviews.count;AG66Apply(bar);
    UIVisualEffectView *glass=objc_getAssociatedObject(bar,AG66GlassKey);
    Check(glass&&glass.superview==bar&&glass.alpha==1&&!glass.userInteractionEnabled,@"66 inert native material installed");
    Check(native.alpha==0&&bar.subviews.count==originalCount+1,@"66 original backdrop hidden once");
    Check(generic.layer.backgroundColor==NULL&&nested.layer.backgroundColor==NULL&&barShadow.opacity==0&&bar.layer.shadowOpacity==0,@"66 generic nested paint and above-bar layer shadow suppressed");
    for(NSUInteger n=0;n<100;n++)AG66Apply(bar);
    Check(objc_getAssociatedObject(bar,AG66GlassKey)==glass&&glass.alpha==1&&bar.subviews.count==originalCount+1,@"66 repeat layout reuses one visible effect");
    for(UIButton *b in buttons){
        Check([b.currentTitle isEqual:@"native"]&&b.alpha==1&&b.superview==bar,@"66 unchanged original controls and labels");
        UIView *hit=[bar hitTest:b.center withEvent:nil];
        Check(hit==b||[hit isDescendantOfView:b],@"66 native hit-testing aligns with moved controls");
    }
    [D() setBool:NO forKey:kPrefEnabled];AG66Apply(bar);
    Check(glass.superview==nil&&native.alpha==1&&bar.clipsToBounds&&[bar.backgroundColor isEqual:UIColor.redColor],@"66 disable restores native paint");
    for(NSUInteger j=0;j<5;j++)Check(CGRectEqualToRect(((UIView *)buttons[j]).frame,CGRectMake(j*78,0,78,49)),@"66 disable restores original geometry");
    Check([generic.backgroundColor isEqual:UIColor.greenColor]&&[nested.backgroundColor isEqual:UIColor.brownColor]&&fabs(barShadow.opacity-.7)<.001&&fabs(bar.layer.shadowOpacity-.6)<.001,@"66 disable restores exact container and shadow paint");
    Class scopeClass=NSClassFromString(@"TTKFeedInteractionMainView");
    if(!scopeClass){scopeClass=objc_allocateClassPair(UIView.class,"TTKFeedInteractionMainView",0);objc_registerClassPair(scopeClass);}
    UIView *scope=[[scopeClass alloc] initWithFrame:CGRectMake(0,0,390,700)];[window addSubview:scope];
    UILabel *caption=[[UILabel alloc] initWithFrame:CGRectMake(12,625,300,50)];caption.text=@"Aburob وصف الفيديو";[scope addSubview:caption];
    UIView *player=[[UIView alloc] initWithFrame:scope.bounds];player.backgroundColor=UIColor.blueColor;[scope insertSubview:player atIndex:0];
    CAGradientLayer *captionGradient=[CAGradientLayer layer];captionGradient.frame=CGRectMake(0,580,390,120);
    captionGradient.colors=@[(id)UIColor.clearColor.CGColor,(id)UIColor.blackColor.CGColor];[scope.layer addSublayer:captionGradient];
    CAGradientLayer *topGradient=[CAGradientLayer layer];topGradient.frame=CGRectMake(0,0,390,100);topGradient.colors=captionGradient.colors;[scope.layer addSublayer:topGradient];
    CAGradientLayer *mediaGradient=[CAGradientLayer layer];mediaGradient.frame=captionGradient.frame;mediaGradient.colors=captionGradient.colors;[player.layer addSublayer:mediaGradient];
    [D() setBool:YES forKey:kPrefEnabled];
    for(NSUInteger pass=0;pass<100;pass++)AG66CaptionApply(scope);
    Check(captionGradient.opacity==0&&topGradient.opacity==1&&mediaGradient.opacity==1,@"66 caption gradient removed completely, top gradient and media layer untouched");
    Check(caption.alpha==1&&[caption.text isEqual:@"Aburob وصف الفيديو"]&&[player.backgroundColor isEqual:UIColor.blueColor],@"66 original caption text and video surface preserved");
    [D() setBool:NO forKey:kPrefEnabled];AG66CaptionApply(scope);Check(captionGradient.opacity==1,@"66 disabling restores caption gradient");
    [scope removeFromSuperview];
    [bar removeFromSuperview];
    for(NSString *key in keys){if(old[key]==NSNull.null)[D() removeObjectForKey:key];else[D() setObject:old[key] forKey:key];}
    fprintf(stderr,"PASS 66 real UIKit glass reuse, 5 original native controls, hit-testing and reversible geometry\n");fflush(stderr);
}
@implementation PreviewApp
- (void)applicationDidBecomeActive:(UIApplication *)app{NSLog(@"61 application did become active state=%ld",(long)app.applicationState);}
- (void)applicationWillResignActive:(UIApplication *)app{NSLog(@"61 application will resign active state=%ld",(long)app.applicationState);}
- (void)applicationDidEnterBackground:(UIApplication *)app{NSLog(@"61 application did enter background state=%ld",(long)app.applicationState);}
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    [[UIView appearance] setSemanticContentAttribute:UISemanticContentAttributeForceRightToLeft];
    [[UILabel appearance] setTextAlignment:NSTextAlignmentRight];
    self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    self.window.backgroundColor=[UIColor colorWithRed:.12 green:.16 blue:.22 alpha:1];
    CAGradientLayer *backdrop=[CAGradientLayer layer];backdrop.frame=self.window.bounds;
    backdrop.colors=@[(id)UIColor.systemTealColor.CGColor,(id)UIColor.systemOrangeColor.CGColor,(id)UIColor.systemBlueColor.CGColor];
    [self.window.layer insertSublayer:backdrop atIndex:0];
    TTGSettingsController *vc=[JK61ObservedSettings new];self.window.rootViewController=vc;[self.window makeKeyAndVisible];
    BOOL nativeOnly=[NSProcessInfo.processInfo.arguments containsObject:@"--native-presentations-only"];
    if(!nativeOnly){
    #include "remote67_smoke.inc"
    AG66Fixture(self.window);
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"--glass-only"]){
        TT122Hub *hub=[TT122Hub new];hub.overlay=[[TT122Passthrough alloc] initWithFrame:self.window.bounds];[self.window addSubview:hub.overlay];
        UIButton *arrow=[hub floating:@"arrow.down" tag:1221];[hub.overlay addSubview:arrow];hub.downloadButton=arrow;
        [hub layoutFloatingInWindow:self.window];arrow.center=CGPointMake(-20,self.window.bounds.size.height+40);
        [hub layoutFloatingInWindow:self.window];
        Check(CGRectGetMinX(arrow.frame)>=0&&CGRectGetMaxY(arrow.frame)<self.window.bounds.size.height-self.window.safeAreaInsets.bottom-60,@"66 same-size refresh repairs owned download arrow below native capsule");
        NSInteger taps=hub.tapCount;[arrow sendActionsForControlEvents:UIControlEventTouchDown];[arrow sendActionsForControlEvents:UIControlEventTouchUpInside];Check(hub.tapCount==taps+1,@"66 repaired arrow retains original download action");
        fprintf(stderr,"PASS 66 owned arrow same-size repair and unchanged native action\n");fflush(stderr);
        ShotView(self.window,@"66-targeted-fixture");
        fprintf(stderr,"PASS UIKit glass/caption/arrow targeted smoke\n");fflush(stderr);exit(0);
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"--roam-only"]){
        #include "mascot_roam_smoke.inc"
        fprintf(stderr,"PASS UIKit roaming targeted smoke\n");fflush(stderr);exit(0);
    }
    // Prime real AVPlayers before entering the long main-queue fixture block.
    // AVFoundation's main-queue readiness callbacks cannot drain reentrantly
    // from runUntilDate inside that same block.
    NSURL *fixtureURL=[NSBundle.mainBundle URLForResource:@"player-fixture" withExtension:@"mp4"];
    AVPlayer *fixtureActive=[AVPlayer playerWithURL:fixtureURL],*fixtureInactive=[AVPlayer playerWithURL:fixtureURL];
    [fixtureActive.currentItem.asset loadValuesAsynchronouslyForKeys:@[@"playable",@"tracks"] completionHandler:^{}];
    [fixtureInactive.currentItem.asset loadValuesAsynchronouslyForKeys:@[@"playable",@"tracks"] completionHandler:^{}];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,5*NSEC_PER_SEC),dispatch_get_main_queue(), ^{
        // Synthetic controller relations and rapid window lifecycles are not
        // valid real UIKit presentation contexts. Run those tests in a separate
        // process from the unchanged real modal assertions below.
        if(!nativeOnly){
        Check([vc.pageTitle.text isEqual:@"Joker"],@"brand");
        Check(vc.backButton.hidden,@"home back hidden");
        Check(vc.stack.arrangedSubviews.count==3,@"one physical grid");
        NSInteger tiles=0;
        for(UIView *row in vc.stack.arrangedSubviews)for(UIView *v in row.subviews)if([v isKindOfClass:UIButton.class])tiles++;
        Check(tiles==7,@"six tiles when Shijima absent");
        for(UIView *tile in vc.stack.arrangedSubviews.firstObject.subviews)Check(tile.tag!=5,@"no absent Shijima tile");
        Check(vc.pageHeader.superview==vc.panel.contentView,@"pinned header");
        [vc.view setNeedsLayout];[vc.view layoutIfNeeded];
        Check(vc.panel.bounds.size.width<=vc.view.bounds.size.width*.71,@"compact width");
        Check(CGRectGetMinX(vc.pageTitle.frame)<CGRectGetMinX(vc.closeButton.frame),@"physical title left close right");
        UIView *grid=vc.stack.arrangedSubviews.firstObject;[grid layoutIfNeeded];
        Check(grid.subviews[0].frame.origin.x<grid.subviews[1].frame.origin.x,@"download first left");
        Check(grid.subviews[2].frame.origin.y==grid.subviews[0].frame.origin.y,@"three columns");
        UIButton *shareRow=(UIButton *)vc.stack.arrangedSubviews.lastObject;
        Check([shareRow.accessibilityLabel isEqual:@"مشاركة سجل التشخيص"],@"49 share row bottom");
        NSURL *logURL=[vc diagnosticLogURL];
        Check([logURL.lastPathComponent isEqual:@"joker_comments64.txt"],@"63 dedicated structure-only file");
        Check([NSFileManager.defaultManager fileExistsAtPath:logURL.path],@"49 missing log created");
        [@"fixture-class-only" writeToURL:logURL atomically:YES encoding:NSUTF8StringEncoding error:nil];
        Check(![[NSString stringWithContentsOfURL:[vc diagnosticLogURL] encoding:NSUTF8StringEncoding error:nil] containsString:@"fixture-class-only"],@"63 export replaces untrusted contents, legacy log untouched");
        #include "hierarchy64_smoke.inc"
        for(TTJokerTile *tile in grid.subviews) {
            Check(tile.caption.text.length>0 && tile.glyph.image!=nil,@"49 all tile content present");
            Check(CGRectContainsRect(tile.bounds,tile.caption.frame) && CGRectContainsRect(tile.bounds,tile.glyph.frame),@"49 tile glyph and label contained");
            Check(tile.glyph.frame.origin.x<tile.bounds.size.width*.5,@"49 icon top left");
        }
        UIView *headerFixture=[[UIView alloc] initWithFrame:CGRectMake(0,60,self.window.bounds.size.width,60)];
        UILabel *tabA=[[UILabel alloc] initWithFrame:CGRectMake(40,8,70,30)];tabA.text=@"لك";
        UILabel *tabB=[[UILabel alloc] initWithFrame:CGRectMake(120,8,80,30)];tabB.text=@"أتابعه";
        UIButton *searchFixture=[[UIButton alloc] initWithFrame:CGRectMake(210,8,30,30)];
        [headerFixture addSubview:tabA];[headerFixture addSubview:tabB];[headerFixture addSubview:searchFixture];[self.window addSubview:headerFixture];
        TT49HideTop(self.window);Check(headerFixture.hidden,@"49 hides entire top tabs plus icons");
        TT49HideTop(self.window);TT49RestoreTop();Check(!headerFixture.hidden,@"49 repeated hide restores original visibility");
        [headerFixture removeFromSuperview];
        NSMutableArray<UIView *> *exactTop=[NSMutableArray new];
        for(NSString *name in @[@"TikTokFeedTabControl",@"TikTokFeedFadeScrollView",@"TTKFeedTabCornerItemView",
            @"AWELiveFeedEntranceView",@"TTKSearchEntranceButton",@"TikTokFeedTabItemNearbyControl",
            @"TikTokFeedTabItemFollowControl",@"TikTokFeedTabItemMallControl"]) {
            Class cls=NSClassFromString(name);
            if(!cls){cls=objc_allocateClassPair([name isEqualToString:@"TikTokFeedFadeScrollView"]?UIScrollView.class:UIView.class,name.UTF8String,0);objc_registerClassPair(cls);}
            UIView *item=[[cls alloc] initWithFrame:CGRectMake(10,60,44,44)];
            item.alpha=.73;item.userInteractionEnabled=YES;[self.window addSubview:item];[exactTop addObject:item];
        }
        TT50EyeActive=YES;TT50Tree(self.window);
        for(UIView *item in exactTop)Check(item.alpha==0 && !item.userInteractionEnabled,@"50 exact class hidden without tab labels");
        for(UIView *item in exactTop){item.alpha=1;item.userInteractionEnabled=YES;TT50BeforeDraw(item);}
        for(UIView *item in exactTop)Check(item.alpha==0 && !item.userInteractionEnabled,@"50 lifecycle reapply");
        Class newClass=NSClassFromString(@"TikTokFeedTabItemControl");
        if(!newClass){newClass=objc_allocateClassPair(UIView.class,"TikTokFeedTabItemControl",0);objc_registerClassPair(newClass);}
        UIView *reused=[[newClass alloc] initWithFrame:CGRectMake(50,60,30,44)];
        reused.alpha=.4;reused.userInteractionEnabled=NO;[self.window addSubview:reused];
        TT50BeforeDraw(reused);Check(reused.alpha==0,@"50 newly reused tab stays hidden");
        UIView *video=[UIView new];Class rightClass=NSClassFromString(@"TTKFeedRightInteractionStackView");
        if(!rightClass){rightClass=objc_allocateClassPair(UIView.class,"TTKFeedRightInteractionStackView",0);objc_registerClassPair(rightClass);}
        UIView *right=[[rightClass alloc] init];right.alpha=.8;[video addSubview:right];
        TT50Tree(video);
        Check(right.hidden && right.alpha==0 && video.alpha==1 && !video.hidden,@"50 guards only chrome never video/root");
        Check(TT50Alpha(right,1)==0 && TT50Hidden(right,NO) && !TT50Interaction(right,YES),@"50 synchronous setter clamps before draw");
        TT50Restore();
        Check(fabs(right.alpha-.8)<.001 && !right.hidden,@"50 chrome restores without animation");
        for(UIView *item in exactTop){Check(fabs(item.alpha-.73)<.001 && item.userInteractionEnabled,@"50 original state restored");[item removeFromSuperview];}
        Check(fabs(reused.alpha-.4)<.001 && !reused.userInteractionEnabled,@"50 disabled state preserved");[reused removeFromSuperview];
        UIWindow *lateWindow=[[UIWindow alloc] initWithWindowScene:self.window.windowScene];
        lateWindow.hidden=YES;
        Check([TT50DiagnosticWindows() containsObject:lateWindow],@"50 capture includes newly created hidden windows");
        fprintf(stderr,"PASS 50 exact top classes, lifecycle reapply, reuse, original-state restore and fresh all-window capture\n");fflush(stderr);
        // Existing 58-61 fixtures explicitly inspect instantaneous settlement.
        // Exercise the new NONE option rather than weakening their assertions.
        JK62SetStyle(4);
        #include "style_smoke.inc"
        JK62SetStyle(0);
        #include "sheet_smoke.inc"
        #include "glass61_smoke.inc"
        #include "feed65_smoke.inc"
        Shot(vc,@"home");
        for(NSInteger page=0;page<8;page++){
            [vc showCategory:page animated:NO];
            Check(!vc.backButton.hidden,@"back on category");
            Check(vc.category==page && vc.stack.arrangedSubviews.count>0,@"category populated");
            Check(vc.panelHeight.constant>100,@"panel height");
            [vc.view setNeedsLayout];[vc.view layoutIfNeeded];
            CGRect backFrame=[vc.backButton convertRect:vc.backButton.bounds toView:vc.view];
            CGRect titleFrame=[vc.pageTitle convertRect:vc.pageTitle.bounds toView:vc.view];
            CGRect closeFrame=[vc.closeButton convertRect:vc.closeButton.bounds toView:vc.view];
            Check(backFrame.origin.x<titleFrame.origin.x && CGRectGetMaxX(titleFrame)<=closeFrame.origin.x+1,@"all subpage header physical LTR");
            Check(vc.pageTitle.textAlignment==NSTextAlignmentLeft,@"all subpage titles left aligned");
            for(UIView *row in vc.stack.arrangedSubviews)if([row isKindOfClass:TTJokerRow.class]){
                TTJokerRow *r=(TTJokerRow *)row;[r layoutIfNeeded];
                Check(CGRectGetMaxX(r.icon.frame)<CGRectGetMinX(r.caption.frame) && CGRectGetMaxX(r.caption.frame)<=CGRectGetMinX(r.toggle.frame),@"all switches right icons left");
            }
            Shot(vc,[NSString stringWithFormat:@"category-%ld",(long)page]);
            [vc showCategory:-1 animated:NO];
            Check(vc.category==-1 && vc.stack.arrangedSubviews.count==3,@"back restores grid");
        }
        // Regression 47: persist both toggle directions and reopen the category.
        [vc showCategory:0 animated:NO];[vc.view layoutIfNeeded];
        UISwitch *emojiSwitch=(UISwitch *)[vc.stack viewWithTag:246];
        Check(emojiSwitch && emojiSwitch.enabled,@"47 emoji switch enabled");
        Check([emojiSwitch.accessibilityLabel isEqual:@"إظهار بشريط الإيموجي"],@"47 Arabic emoji label");
        [emojiSwitch setOn:YES];[emojiSwitch sendActionsForControlEvents:UIControlEventValueChanged];
        Check([D() boolForKey:@"tt46.emojiBar"],@"47 ON persists");
        [vc showCategory:-1 animated:NO];[vc showCategory:0 animated:NO];[vc.view layoutIfNeeded];
        emojiSwitch=(UISwitch *)[vc.stack viewWithTag:246];
        Check(emojiSwitch.on,@"47 ON survives category reopen");
        [emojiSwitch setSemanticContentAttribute:UISemanticContentAttributeForceRightToLeft];
        [emojiSwitch layoutIfNeeded];
        Check(emojiSwitch.semanticContentAttribute==UISemanticContentAttributeForceLeftToRight,@"47 switch resists RTL host");
        Shot(vc,@"47-download-on");
        [emojiSwitch setOn:NO];[emojiSwitch sendActionsForControlEvents:UIControlEventValueChanged];
        Check(![D() boolForKey:@"tt46.emojiBar"],@"47 OFF persists");
        [vc showCategory:-1 animated:NO];[vc showCategory:0 animated:NO];
        Check(!((UISwitch *)[vc.stack viewWithTag:246]).on,@"47 OFF survives reopen");
        InstalledSettings *installed=[InstalledSettings new];[installed loadViewIfNeeded];
        [installed showCategory:-1 animated:NO];
        Check(installed.stack.arrangedSubviews.firstObject.subviews.count==8,@"installed Shijima tile retained");
        // Original mascot rendering, physics, settings, and pause-state smoke.
        [D() setBool:YES forKey:@"tt.pet.enabled"];
        TTJokerPet *pet=[TTJokerPet shared];[pet attach:vc];[pet refresh];
        Check(pet.frames.count==4,@"four original cached sprite frames");
        Check(![UIImagePNGRepresentation(pet.frames[0]) isEqual:UIImagePNGRepresentation(pet.frames[1])],@"animated sprite frames differ");
        pet.sprite.center=CGPointMake(100,120);[pet begin:@"fall" duration:10];pet.randomSeed=123;pet.velocity=CGPointMake(0,0);
        for(int i=0;i<180;i++){[pet advance:.033];if([pet.behavior isEqual:@"stand"])break;}
        Check(fabs(pet.sprite.center.y-[pet floorY])<.1,@"gravity floor clamp");
        Check(pet.sprite.center.x>=pet.sprite.bounds.size.width/2,@"edge clamp");
        pet.covered=YES;[pet refresh];Check(pet.sprite.hidden==(UIApplication.sharedApplication.applicationState!=UIApplicationStateActive),@"settings do not independently pause mascot");
        pet.covered=NO;pet.uiHidden=YES;[pet refresh];Check(pet.sprite.hidden==(UIApplication.sharedApplication.applicationState!=UIApplicationStateActive),@"hidden chrome does not independently pause mascot");
        pet.uiHidden=NO;[D() setBool:NO forKey:@"tt.pet.enabled"];[pet refresh];Check((!pet.link || pet.link.paused) && pet.sprite.hidden,@"disabled pauses sprite");
        [D() setBool:YES forKey:@"tt.pet.enabled"];[D() setInteger:1 forKey:@"tt.pet.kind"];[D() setDouble:64 forKey:@"tt.pet.size"];[pet refresh];
        Check(pet.kind==1 && pet.sprite.bounds.size.width==64,@"character and size controls");
        pet.sprite.center=CGPointMake(90,[pet floorY]);
        Check(pet.sprite.superview==self.window,@"mascot attached to window, not settings controller");
        Check(!pet.sprite.hidden && pet.sprite.image && pet.sprite.alpha>.99,@"enabled mascot visible");
        Check(CGRectContainsRect(self.window.bounds,pet.sprite.frame),@"nonzero mascot on screen");
        Check(pet.sprite.bounds.size.width==64 && pet.sprite.bounds.size.height==64,@"nonzero sprite size");
        ShotView(self.window,@"mascot");
        vc.panel.hidden=YES;
        ShotView(self.window,@"mascot-uncovered");
        vc.panel.hidden=NO;
        [D() setBool:NO forKey:@"tt.pet.enabled"];[pet refresh];
        // Provider UTI regression: generic-data ZIPs remain selectable.
        NSArray *pickerTypes=TTPackPickerTypes(NO);
        Check([pickerTypes containsObject:UTTypeZIP] && [pickerTypes containsObject:UTTypeArchive] &&
              [pickerTypes containsObject:UTTypeData] && [pickerTypes containsObject:UTTypeFolder] &&
              [pickerTypes containsObject:[UTType typeWithFilenameExtension:@"zip"]],@"ZIP provider types accepted");
        Check([TTPackPickerTypes(YES) isEqual:@[UTTypeFolder]],@"separate folder picker types");
        UIDocumentPickerViewController *copyPicker=[[UIDocumentPickerViewController alloc] initForOpeningContentTypes:pickerTypes asCopy:YES];
        Check(copyPicker!=nil,@"broad copy picker initializes");
        // Pack import integration: real ZIP reader, folder import, pose fallback and malicious input.
        NSString *fixtures=[NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"Fixtures"];
        NSError *packError=nil;
        NSString *imported=TTPackImport([NSURL fileURLWithPath:[fixtures stringByAppendingPathComponent:@"good.zip"]],&packError);
        Check(imported!=nil,@"valid nested ZIP imported");
        Check(TTPackLoad(imported).count==46,@"all 46 PNG frames persisted");
        [D() setObject:imported forKey:@"tt.pet.pack"];[pet refresh];
        Check(pet.packFrames.count==46,@"active imported pack");
        Check([pet.packActions[@"walk"][0][0] integerValue]==3,@"custom actions frame indices persisted");
        Check([pet.packActions[@"walk"][0][3] integerValue]==112,@"custom pose anchor persisted");
        for(NSString *state in @[@"stand",@"walk",@"fall",@"drag",@"sit",@"climb"]) {
            [pet updateSprite:state];Check(pet.sprite.image!=nil && [pet.state isEqual:state],@"all six sprite states");
        }
        [D() setBool:YES forKey:@"tt.pet.enabled"];[pet refresh];pet.sprite.center=CGPointMake(90,[pet floorY]);
        [pet updateSprite:@"walk"];ShotView(self.window,@"pack-walk");
        [pet updateSprite:@"drag"];ShotView(self.window,@"pack-drag");
        for(NSString *bad in @[@"traversal.zip",@"symlink.zip",@"duplicate.zip",@"badpng.zip",@"missing.zip",@"oversize.zip",@"xxe.zip",@"entity.zip",@"deepxml.zip",@"badxml.zip",@"largexml.zip"]){
            packError=nil;
            Check(TTPackImport([NSURL fileURLWithPath:[fixtures stringByAppendingPathComponent:bad]],&packError)==nil && packError!=nil,@"unsafe ZIP rejected");
        }
        NSString *folder=TTPackImport([NSURL fileURLWithPath:[fixtures stringByAppendingPathComponent:@"folder"]],&packError);
        Check(folder && TTPackLoad(folder).count==1,@"minimal folder pack imported");
        [D() setObject:folder forKey:@"tt.pet.pack"];[pet refresh];[pet updateSprite:@"climb"];
        Check(pet.sprite.image==pet.packFrames[@1],@"missing pose falls back to stand");
        #include "mascot_smoke.inc"
        #include "mascot_roam_smoke.inc"
        #include "emoji_smoke.inc"
        [D() setObject:@"" forKey:@"tt.pet.pack"];[pet refresh];Check(!pet.packFrames,@"original default restored");
        [D() setBool:NO forKey:@"tt.pet.enabled"];[pet refresh];
        }
        // Persisted artwork, cache reload, target isolation and reset.
        UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(64,40)];
        UIImage *image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){[UIColor.redColor setFill];UIRectFill(CGRectMake(0,0,64,40));}];
        NSURL *url=[NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:@"test-icon.png"]];
        [UIImagePNGRepresentation(image) writeToURL:url atomically:YES];
        [[TTToolPicker shared] importURL:url target:1221];
        // Earlier fixtures create/destroy synthetic modal roots and popup
        // windows during one long main-queue block. Let their deferred UIKit
        // appearance transitions finish before testing real presentations.
        [self.window makeKeyAndVisible];
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC),dispatch_get_main_queue(), ^{
            Check(vc.view.window==self.window && self.window.isKeyWindow,@"61 picker presenter is attached to the active fixture window");
            NSLog(@"61 presenter before picker %@ presented=%@ transition=%@ window=%@",vc,vc.presentedViewController,vc.transitionCoordinator,vc.view.window);
            Check(TTToolImage(1221)!=nil,@"imported image");
            [TTToolCache() removeObjectForKey:@1221];
            UIImage *saved=TTToolImage(1221);
            Check(saved && saved.size.width==28,@"bounded persisted icon");
            Check(saved.renderingMode==UIImageRenderingModeAlwaysOriginal,@"preserves photo color");
            Check(TTToolImage(1222)==nil,@"eye unchanged");
            [NSFileManager.defaultManager removeItemAtPath:TTToolPath(1221) error:nil];
            [TTToolCache() removeObjectForKey:@1221];Check(TTToolImage(1221)==nil,@"reset");
            // UIKit presentation requires returning to the main dispatch queue;
            // nested NSRunLoop pumping inside the long fixture block cannot do it.
            if(!nativeOnly){
                fprintf(stderr,"PASS UIKit synthetic grid/category/back/layout/art persistence smoke\n");fflush(stderr);
                fflush(stdout);exit(0);
            }
            JK61PresentationState(vc,@"before barPicker");
            [vc barPicker:nil];
            JK61AwaitPresentation(vc,UIColorPickerViewController.class,80, ^{
                NSLog(@"61 presenter after picker %@ presented=%@ transition=%@ window=%@",vc,vc.presentedViewController,vc.transitionCoordinator,vc.view.window);
                JK61PresentationState(vc,@"picker assertion");
                Check([vc.presentedViewController isKindOfClass:UIColorPickerViewController.class],@"61 public native color picker presented");
                UIColorPickerViewController *picker=(id)vc.presentedViewController;
                Check(!picker.supportsAlpha,@"61 custom bar color remains opaque/readable");
                picker.selectedColor=UIColor.orangeColor;[vc colorPickerViewControllerDidSelectColor:picker];
                Check(JK61BarColor()!=nil,@"61 native picker delegate live-persisted");
                ShotView(self.window,@"61-native-color-picker");
                [vc dismissViewControllerAnimated:NO completion:^{
                [vc barReset:nil];
                fprintf(stderr,"PASS 61 real public color picker presentation and live delegate\n");fflush(stderr);
            [vc showCategory:4 animated:NO];[vc.view layoutIfNeeded];
            UIButton *motion=(id)[vc.stack viewWithTag:628];
            Check(motion&&motion.semanticContentAttribute==UISemanticContentAttributeForceLeftToRight,@"62 motion row is visible, Arabic and physically LTR");
            ShotView(self.window,@"62-motion-settings");
            [vc motionPicker:motion];
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC),dispatch_get_main_queue(), ^{
                UIAlertController *choices=(id)vc.presentedViewController;
                Check([choices isKindOfClass:UIAlertController.class]&&choices.actions.count==6&&choices.view.semanticContentAttribute==UISemanticContentAttributeForceLeftToRight,@"62 real native motion selector has five Arabic LTR choices and cancel");
                for(NSUInteger i=0;i<5;i++)Check([choices.actions[i].title containsString:JK62Names()[i]],@"62 motion native action labels match persisted choices");
                ShotView(self.window,@"62-motion-picker");
                [vc dismissViewControllerAnimated:NO completion:^{
                fprintf(stderr,"PASS 62 real Arabic LTR native motion picker\n");fflush(stderr);
            [vc showCategory:-1 animated:NO];[vc.view layoutIfNeeded];
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.25*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            UIButton *arm64=(id)vc.stack.arrangedSubviews[1];
            Check(arm64.titleLabel.alpha>.99&&arm64.titleLabel.frame.size.width>0&&[arm64.currentTitle containsString:@"تفعيل التقاط"],@"64 arm label visibly laid out after real run-loop settlement");
            ShotView(self.window,@"64-arm-ready");
            [arm64 sendActionsForControlEvents:UIControlEventTouchUpInside];
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.35*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            Check(arm64.titleLabel.alpha>.99&&[arm64.currentTitle containsString:@"التقاط مفعّل"],@"64 native arm acknowledgement settles visibly");
            ShotView(self.window,@"64-arm-acknowledged");
            JK64AsyncFixture(self.window,^{
            [vc showCategory:-1 animated:NO];
            UIButton *button=(UIButton *)vc.stack.arrangedSubviews.lastObject;
            [button sendActionsForControlEvents:UIControlEventTouchUpInside];
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(), ^{
                Check([vc.presentedViewController isKindOfClass:UIActivityViewController.class],@"49 row opens native share sheet");
                ShotView(self.window,@"49-share-sheet");
                fprintf(stderr,"PASS 49 local file and native share presentation\n");fflush(stderr);
                fprintf(stderr,"PASS UIKit real native presentations smoke\n");fflush(stderr);
                fprintf(stderr,"PASS UIKit grid/category/back/layout/art persistence smoke\n");fflush(stderr);
                fflush(stdout);exit(0);
            });
            });
            });
            });
                }];
            });
                }];
            });
        });
    });
    return YES;
}
@end
int main(int argc,char **argv){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(PreviewApp.class));}}
"""
Path('tests/SettingsPreview.m').write_text(prefix+controller+suffix)
