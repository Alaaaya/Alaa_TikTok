// Reels v2 simulator fixture: native-like TikTok dummy views + the REAL tweak dylib
// (Tweak.x compiled for the simulator). Used for assertions (--test) and for the
// before/after screenshots (--state NAME). The "before" run loads the dylib built from
// the base commit; the "after" run loads hark/reels-v2.
// Arabic runs (-AppleLanguages (ar)) also mirror UIView frames of non-UIKit classes,
// the way TikTok's RTL layer does on device.
#import <UIKit/UIKit.h>
#import <dlfcn.h>
#import <objc/runtime.h>
#import <objc/message.h>

static BOOL gRTL;static NSString *gState=@"idle",*gTweak=@"after";static NSInteger gLabelsMode=0;
static NSMutableArray<NSString *> *gTaps;
static void Log(NSString *format,...){va_list a;va_start(a,format);NSString *t=[[NSString alloc] initWithFormat:format arguments:a];va_end(a);fprintf(stderr,"%s\n",t.UTF8String);fflush(stderr);}
static int gFails=0;
static void Check(BOOL ok,NSString *what){Log(@"%@ %@",ok?@"PASS":@"FAIL",what);if(!ok)gFails++;}
static void Spin(NSTimeInterval t){[[NSRunLoop mainRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:t]];}

#pragma mark - Host-app RTL frame mirroring (TikTok-like)
static IMP gSetFrame;
static void RTLSetFrame(UIView *self,SEL _cmd,CGRect f){
    if(gRTL&&self.superview){NSString *n=NSStringFromClass(self.class);
        if(![n hasPrefix:@"UI"]&&![n hasPrefix:@"_"]&&![n hasPrefix:@"CA"]&&![n hasPrefix:@"Fixture"])f.origin.x=self.superview.bounds.size.width-f.origin.x-f.size.width;}
    ((void(*)(id,SEL,CGRect))gSetFrame)(self,_cmd,f);
}

#pragma mark - Native-like TikTok classes (names match the real app)
@interface FixtureRecorder:NSObject @end
@implementation FixtureRecorder
- (void)tap:(UIView *)sender{NSString *n=objc_getAssociatedObject(sender,"fixture.id");[gTaps addObject:n?:@"?"];}
// TikTok-like long-press options panel handler: acts on Began, at a point inside the video.
- (void)handleLongPress:(UILongPressGestureRecognizer *)g{
    if(g.state!=UIGestureRecognizerStateBegan)return;
    CGPoint p=[g locationInView:g.view];[gTaps addObject:CGRectContainsPoint(g.view.bounds,p)?@"longpress":@"longpress-outside"];
}
@end
static FixtureRecorder *gRecorder;
@interface FixtureVerticalPager:UIScrollView
@property(nonatomic) BOOL fakeDragging;
@end
@implementation FixtureVerticalPager
- (BOOL)isDragging{return NO;}
- (void)setContentOffset:(CGPoint)offset {
    // Simulate a collection/pager implementation that bypasses the hooked setter.
    [self willChangeValueForKey:@"contentOffset"];
    CGRect b=self.bounds;b.origin=offset;[super setBounds:b];
    [self didChangeValueForKey:@"contentOffset"];
}
@end
@interface TTKTabBar:UIView @end
@implementation TTKTabBar
- (void)layoutSubviews{[super layoutSubviews];NSUInteger i=0;CGFloat W=self.bounds.size.width;
    for(UIView *v in self.subviews){NSString *n=NSStringFromClass(v.class);
        if([n isEqualToString:@"TTKTabBarButton"]||[n isEqualToString:@"AWETabBarPlusButton"]){v.frame=CGRectMake(W*i/5,0,W/5,49);i++;}
        else if([v isKindOfClass:UITabBar.class])v.frame=CGRectMake(0,0,W,49);}}
@end
@interface TTKTabBarButton:UIControl @end
@implementation TTKTabBarButton @end
@interface AWETabBarPlusButton:UIControl @end
@implementation AWETabBarPlusButton @end
@interface TTKFakeTabBar:UITabBar @end
@implementation TTKFakeTabBar @end
@interface TTKSearchEntranceButton:UIControl @end
@implementation TTKSearchEntranceButton @end
@interface TTKFeedTabCornerItemView:UIView @end
@implementation TTKFeedTabCornerItemView @end
@interface TikTokFeedTabControl:UIView @end
@implementation TikTokFeedTabControl @end
@interface TTKFeedRightInteractionStackView:UIView @end
@implementation TTKFeedRightInteractionStackView @end
@interface AWEFeedVideoButton:UIControl
@property(nonatomic,copy) NSString *imageNameString;
@end
@implementation AWEFeedVideoButton @end
@interface AWEPlayInteractionMusicView:UIView @end
@implementation AWEPlayInteractionMusicView @end
@interface AWEPlayInteractionAuthorView:UIView @end
@implementation AWEPlayInteractionAuthorView @end
@interface AWEPlayInteractionView:UIView @end
@implementation AWEPlayInteractionView @end
@interface TTPlayerView:UIView @end
@implementation TTPlayerView @end

// Source-backed end-of-video native pipeline fixture. Hooks are installed by
// dlopen exactly as they are for TikTok, not by calling a test-only entrypoint.
@interface AWENewFeedTableViewController:UIViewController
@property(nonatomic) NSUInteger advances;
@end
@implementation AWENewFeedTableViewController
- (void)scrollToNextVideo{self.advances++;}
@end
@interface FixturePlayerContainer:NSObject
@property(nonatomic,strong) UIViewController *parentViewController;
@end
@implementation FixturePlayerContainer @end
@interface AWEPlayVideoPlayerController:NSObject
@property(nonatomic,strong) FixturePlayerContainer *container;
@property(nonatomic) NSUInteger loops;
@end
@implementation AWEPlayVideoPlayerController
- (void)playerWillLoopPlaying:(id)player{self.loops++;}
@end

static UIImage *Bundled(NSString *name){return [UIImage imageWithContentsOfFile:[NSBundle.mainBundle pathForResource:name ofType:nil]];}
static UIImageView *Symbol(NSString *name,CGFloat size){UIImageView *v=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:name withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:size weight:UIImageSymbolWeightSemibold]]];v.tintColor=UIColor.whiteColor;v.contentMode=UIViewContentModeCenter;return v;}
static UILabel *Label(NSString *text,CGFloat size,UIFontWeight w){UILabel *l=[UILabel new];l.text=text;l.textColor=UIColor.whiteColor;l.font=[UIFont systemFontOfSize:size weight:w];l.textAlignment=NSTextAlignmentCenter;return l;}

static NSArray *TabTitles(void){
    if(gLabelsMode==1)return @[@"T-a",@"T-b",@"T-c",@"T-d"]; // no known keyword: forces the fake-bar title path
    return gRTL?@[@"الرئيسية",@"الأصدقاء",@"البريد الوارد",@"الملف الشخصي"]:@[@"Home",@"Friends",@"Inbox",@"Profile"];
}
static UIView *gBar,*gFeedCells[3];static FixtureVerticalPager *gFeed;static TTKFakeTabBar *gFake;
static UIView *BuildCell(CGFloat W,CGFloat H,NSUInteger index){
    UIView *cell=[[UIView alloc] initWithFrame:CGRectMake(0,H*index,W,H)];cell.clipsToBounds=YES;cell.backgroundColor=UIColor.blackColor;
    // Player inset to the native bar top, as on device.
    TTPlayerView *player=[[TTPlayerView alloc] initWithFrame:CGRectMake(0,0,W,H-83)];
    UIImageView *frame=[[UIImageView alloc] initWithImage:Bundled(@"reelsv2-frame.jpg")];frame.contentMode=UIViewContentModeScaleAspectFill;frame.clipsToBounds=YES;
    frame.frame=CGRectMake(0,0,W,H);frame.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;player.clipsToBounds=YES;[player addSubview:frame];[cell addSubview:player];
    if(index!=0){UIView *tint=[[UIView alloc] initWithFrame:player.bounds];tint.backgroundColor=[UIColor colorWithHue:index*.3 saturation:.6 brightness:.3 alpha:.55];[player addSubview:tint];}
    // Interaction view with TikTok's long-press options panel recognizer.
    AWEPlayInteractionView *interaction=[[AWEPlayInteractionView alloc] initWithFrame:CGRectMake(0,0,W,H-83)];
    UILongPressGestureRecognizer *press=[[UILongPressGestureRecognizer alloc] initWithTarget:gRecorder action:@selector(handleLongPress:)];[interaction addGestureRecognizer:press];
    [cell addSubview:interaction];
    // Native right rail with avatar, like, comment, save, share and music disc.
    TTKFeedRightInteractionStackView *rail=[[TTKFeedRightInteractionStackView alloc] initWithFrame:CGRectMake(W-64,H-83-470,60,450)];
    [cell addSubview:rail];
    UIControl *avatarHost=[[UIControl alloc] initWithFrame:CGRectMake(6,0,48,48)];
    objc_setAssociatedObject(avatarHost,"fixture.id",@"creator",OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [avatarHost addTarget:gRecorder action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];[rail addSubview:avatarHost];
    UIImageView *avatar=[[UIImageView alloc] initWithImage:Bundled(@"reelsv2-cover.jpg")];avatar.frame=CGRectMake(0,0,48,48);avatar.layer.cornerRadius=24;avatar.clipsToBounds=YES;avatar.layer.borderWidth=1.5;avatar.layer.borderColor=UIColor.whiteColor.CGColor;[avatarHost addSubview:avatar];
    UIView *plus=[[UIView alloc] initWithFrame:CGRectMake(20,40,20,20)];plus.backgroundColor=[UIColor colorWithRed:1 green:.17 blue:.33 alpha:1];plus.layer.cornerRadius=10;[rail addSubview:plus];
    NSArray *names=@[@"icon_home_like",@"icon_comment",@"icon_collect",@"icon_share"],*symbols=@[@"heart.fill",@"ellipsis.message.fill",@"bookmark.fill",@"arrowshape.turn.up.right.fill"],*counts=@[@"85.8K",@"161",@"1631",@"9228"],*kinds=@[@"like",@"comment",@"save",@"share"];
    for(NSUInteger i=0;i<4;i++){
        AWEFeedVideoButton *b=[[AWEFeedVideoButton alloc] initWithFrame:CGRectMake(0,78+i*78,60,70)];b.imageNameString=names[i];
        UIImageView *icon=Symbol(symbols[i],30);icon.frame=CGRectMake(0,0,60,44);[b addSubview:icon];
        UILabel *c=Label(counts[i],13,UIFontWeightSemibold);c.frame=CGRectMake(0,46,60,18);[b addSubview:c];
        objc_setAssociatedObject(b,"fixture.id",kinds[i],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [b addTarget:gRecorder action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];[rail addSubview:b];
    }
    AWEPlayInteractionMusicView *music=[[AWEPlayInteractionMusicView alloc] initWithFrame:CGRectMake(W-58,H-83-60,46,46)];
    UIImageView *disc=[[UIImageView alloc] initWithImage:Bundled(@"reelsv2-cover.jpg")];disc.frame=CGRectMake(5,5,36,36);disc.layer.cornerRadius=18;disc.clipsToBounds=YES;
    music.backgroundColor=[UIColor colorWithWhite:.12 alpha:1];music.layer.cornerRadius=23;[music addSubview:disc];[cell addSubview:music];
    // Author and caption (native, untouched by the tweak).
    AWEPlayInteractionAuthorView *author=[[AWEPlayInteractionAuthorView alloc] initWithFrame:CGRectMake(12,H-83-92,300,72)];
    UILabel *name=Label(gRTL?@"سارة.سفر":@"sara.travels",17,UIFontWeightBold);name.textAlignment=gRTL?NSTextAlignmentRight:NSTextAlignmentLeft;name.frame=CGRectMake(0,0,300,22);name.autoresizingMask=UIViewAutoresizingFlexibleWidth;[author addSubview:name];
    UILabel *cap=Label(gRTL?@"أحلى نزهة بالمدينة القديمة ☀️ #سفر":@"Golden hour in the old town ☀️ #travel",15,UIFontWeightRegular);cap.textAlignment=name.textAlignment;cap.frame=CGRectMake(0,26,300,20);cap.autoresizingMask=UIViewAutoresizingFlexibleWidth;[author addSubview:cap];
    UILabel *song=Label(gRTL?@"♫ الصوت الأصلي":@"♫ original sound",13,UIFontWeightMedium);song.textAlignment=name.textAlignment;song.frame=CGRectMake(0,50,300,18);song.autoresizingMask=UIViewAutoresizingFlexibleWidth;[author addSubview:song];
    [cell addSubview:author];
    return cell;
}
// TikTok places views with frames; under RTL its layer mirrors them. Re-assign once.
static void MirrorOnce(UIView *v,NSUInteger depth){
    for(UIView *c in v.subviews){NSString *n=NSStringFromClass(c.class);
        if([n isEqualToString:@"TTKTabBar"])continue; // its layoutSubviews sets mirrored frames itself
        if(![n hasPrefix:@"UI"])c.frame=c.frame;
        if(depth<8)MirrorOnce(c,depth+1);}
}
static UIViewController *BuildTikTok(UIWindow *w){
    UIViewController *vc=[UIViewController new];UIView *root=vc.view;root.backgroundColor=UIColor.blackColor;
    CGFloat W=w.bounds.size.width,H=w.bounds.size.height;
    gFeed=[[FixtureVerticalPager alloc] initWithFrame:CGRectMake(0,0,W,H)];gFeed.pagingEnabled=YES;gFeed.contentSize=CGSizeMake(W,H*3);
    gFeed.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;gFeed.showsVerticalScrollIndicator=NO;
    for(NSUInteger i=0;i<3;i++){gFeedCells[i]=BuildCell(W,H,i);[gFeed addSubview:gFeedCells[i]];}
    [root addSubview:gFeed];
    // Native header: Following | For You, LIVE corner item, search entrance.
    TikTokFeedTabControl *tabs=[[TikTokFeedTabControl alloc] initWithFrame:CGRectMake(W/2-110,w.safeAreaInsets.top+4,220,40)];
    UILabel *following=Label(gRTL?@"المتابَعون":@"Following",17,UIFontWeightSemibold);following.alpha=.7;following.frame=CGRectMake(0,0,110,40);[tabs addSubview:following];
    UILabel *fy=Label(gRTL?@"لك":@"For You",17,UIFontWeightBold);fy.frame=CGRectMake(110,0,110,40);[tabs addSubview:fy];[root addSubview:tabs];
    TTKFeedTabCornerItemView *live=[[TTKFeedTabCornerItemView alloc] initWithFrame:CGRectMake(12,w.safeAreaInsets.top+6,36,36)];UIImageView *tv=Symbol(@"tv",20);tv.frame=live.bounds;[live addSubview:tv];[root addSubview:live];
    TTKSearchEntranceButton *search=[[TTKSearchEntranceButton alloc] initWithFrame:CGRectMake(W-48,w.safeAreaInsets.top+6,36,36)];UIImageView *mg=Symbol(@"magnifyingglass",20);mg.frame=search.bounds;[search addSubview:mg];
    objc_setAssociatedObject(search,"fixture.id",@"search",OBJC_ASSOCIATION_RETAIN_NONATOMIC);[search addTarget:gRecorder action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];[root addSubview:search];
    // Native TikTok tab bar: four TTKTabBarButton + AWETabBarPlusButton, logical subview order.
    TTKTabBar *bar=[[TTKTabBar alloc] initWithFrame:CGRectMake(0,H-83,W,83)];bar.backgroundColor=UIColor.blackColor;gBar=bar;
    gFake=[[TTKFakeTabBar alloc] initWithFrame:CGRectMake(0,0,W,49)];gFake.userInteractionEnabled=NO;gFake.barTintColor=UIColor.blackColor;
    NSArray *titles=TabTitles();NSMutableArray *items=[NSMutableArray new];for(NSString *t in titles)[items addObject:[[UITabBarItem alloc] initWithTitle:t image:nil tag:0]];
    gFake.items=items;gFake.selectedItem=items[0];[bar addSubview:gFake];
    NSArray *ids=@[@"home",@"friends",@"create",@"inbox",@"profile"],*sym=@[@"house.fill",@"person.2",@"plus",@"tray",@"person"];
    for(NSUInteger i=0;i<5;i++){
        UIControl *b=i==2?[AWETabBarPlusButton new]:[TTKTabBarButton new];
        objc_setAssociatedObject(b,"fixture.id",ids[i],OBJC_ASSOCIATION_RETAIN_NONATOMIC);[b addTarget:gRecorder action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];
        if(i==2){UIView *pill=[[UIView alloc] initWithFrame:CGRectMake(20,8,46,30)];pill.backgroundColor=UIColor.whiteColor;pill.layer.cornerRadius=8;pill.userInteractionEnabled=NO;UIImageView *p=Symbol(@"plus",18);p.tintColor=UIColor.blackColor;p.frame=pill.bounds;[pill addSubview:p];[b addSubview:pill];b.accessibilityLabel=gRTL?@"إنشاء":@"Create";}
        else {NSString *t=titles[i<2?i:i-1];UIImageView *ic=Symbol(sym[i],20);ic.frame=CGRectMake(0,4,86,24);ic.userInteractionEnabled=NO;[b addSubview:ic];UILabel *l=Label(t,10,UIFontWeightMedium);l.frame=CGRectMake(0,30,86,14);[b addSubview:l];b.accessibilityLabel=t;}
        [bar addSubview:b];
    }
    [root addSubview:bar];
    if(gRTL)MirrorOnce(root,0);
    return vc;
}

#pragma mark - Tweak access
static void (*gApply)(UIWindow *);
static UIView *Find(UIView *v,NSString *ident){if([v.accessibilityIdentifier isEqualToString:ident])return v;for(UIView *c in v.subviews){UIView *f=Find(c,ident);if(f)return f;}return nil;}
static CGRect WR(UIView *v){return [v convertRect:v.bounds toView:nil];}
static void Apply(UIWindow *w){[gBar setNeedsLayout];[gBar layoutIfNeeded];if(gApply)gApply(w);Spin(.15);if(gApply)gApply(w);}
static void ScrollEvents(NSUInteger n,CGFloat dy){gFeed.fakeDragging=YES;for(NSUInteger i=0;i<n;i++){CGPoint o=gFeed.contentOffset;o.y+=dy;gFeed.contentOffset=o;Spin(1/60.0);}}
static void StopScroll(void){gFeed.fakeDragging=NO;}
static void SetMode(NSInteger m){[NSUserDefaults.standardUserDefaults setInteger:m forKey:@"tt.reference69.scrollMode"];}
static void SetBg(NSInteger b){[NSUserDefaults.standardUserDefaults setInteger:b forKey:@"tt.reference69.barBackground"];}
static void Tap(UIView *root,NSString *ident){UIControl *c=(id)Find(root,ident);[c sendActionsForControlEvents:UIControlEventTouchUpInside];}
static NSString *Docs(void){return NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject;}
static NSString *DebugLog(void){return [NSString stringWithContentsOfFile:[Docs() stringByAppendingPathComponent:@"joker_debug.txt"] encoding:NSUTF8StringEncoding error:nil]?:@"";}
static void Shot(UIWindow *w,NSString *name){
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithBounds:w.bounds];
    UIImage *im=[r imageWithActions:^(UIGraphicsImageRendererContext *c){[w drawViewHierarchyInRect:w.bounds afterScreenUpdates:YES];}];
    NSString *dir=[Docs() stringByAppendingPathComponent:@"shots"];[NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
    [UIImagePNGRepresentation(im) writeToFile:[dir stringByAppendingPathComponent:[name stringByAppendingString:@".png"]] atomically:YES];
}
static void Ready(NSString *name){
    NSString *p=[Docs() stringByAppendingPathComponent:[NSString stringWithFormat:@"ready-%@",name]];[@"1" writeToFile:p atomically:YES encoding:NSUTF8StringEncoding error:nil];Log(@"READY %@",name);
}

#pragma mark - Assertions (after build only)
static UIViewController *AppearanceController(void){
    UIViewController *settings=[NSClassFromString(@"TTGSettingsController") new];[settings loadViewIfNeeded];
    ((void(*)(id,SEL,NSInteger,BOOL))objc_msgSend)(settings,NSSelectorFromString(@"showCategory:animated:"),4,NO);
    return settings;
}
static UISegmentedControl *AppearancePicker(void){
    UIViewController *settings=AppearanceController();
    NSMutableArray *queue=[NSMutableArray arrayWithObject:settings.view];
    while(queue.count){UIView *v=queue.lastObject;[queue removeLastObject];
        if([v isKindOfClass:UISegmentedControl.class]&&[v.accessibilityLabel isEqualToString:@"نمط الواجهة"])return (id)v;
        [queue addObjectsFromArray:v.subviews];
    }return nil;
}
static void RunTests(UIWindow *w){
    UIView *root=w.rootViewController.view;CGFloat W=w.bounds.size.width,H=w.bounds.size.height;NSString *L=gRTL?@"AR":@"EN";
    SetMode(0);SetBg(0);Apply(w);
    UIView *surface=Find(root,@"reelsv2.surface");Check(surface!=nil,[L stringByAppendingString:@" overlay attached"]);
    UISwitch *autoSwitch=(id)Find(root,@"reelsv2.autoScroll");UIView *creator=Find(root,@"reelsv2.creator");
    Check(autoSwitch&&!autoSwitch.hidden&&creator&&!creator.hidden,[L stringByAppendingString:@" visible auto-scroll switch and creator avatar"]);
    Check(CGRectGetMaxY(WR(Find(root,@"reelsv2.autoPanel")))<CGRectGetMinY(WR(creator))&&fabs(CGRectGetMidX(WR(autoSwitch))-CGRectGetMidX(WR(creator)))<2,[L stringByAppendingString:@" small switch directly above creator on native rail side"]);
    Check([autoSwitch.accessibilityLabel isEqualToString:gRTL?@"تمرير تلقائي":@"Auto-scroll"],[L stringByAppendingString:@" switch label localized"]);
    UIView *creatorHit=[w hitTest:CGPointMake(CGRectGetMidX(WR(creator)),CGRectGetMidY(WR(creator))) withEvent:nil];
    Check(creatorHit==creator,[L stringByAppendingString:@" physical hit-test reaches creator proxy"]);
    [gTaps removeAllObjects];[(UIControl *)creatorHit sendActionsForControlEvents:UIControlEventTouchUpInside];
    Check([gTaps.lastObject isEqualToString:@"creator"],[L stringByAppendingString:@" noninteractive avatar image forwards to native actionable parent"]);
    UIView *switchHit=[w hitTest:CGPointMake(CGRectGetMidX(WR(autoSwitch)),CGRectGetMidY(WR(autoSwitch))) withEvent:nil];
    BOOL switchReachable=NO;for(UIView *v=switchHit;v;v=v.superview)if(v==autoSwitch)switchReachable=YES;
    Check(switchReachable,[L stringByAppendingString:@" physical hit-test reaches auto-scroll switch"]);
    // Keep root owned by its original controller; the native feed only needs a window-attached view.
    AWENewFeedTableViewController *nativeFeed=[AWENewFeedTableViewController new];nativeFeed.view=[[UIView alloc] initWithFrame:CGRectZero];[root addSubview:nativeFeed.view];
    AWEPlayVideoPlayerController *nativePlayer=[AWEPlayVideoPlayerController new];nativePlayer.container=[FixturePlayerContainer new];nativePlayer.container.parentViewController=nativeFeed;
    autoSwitch.on=NO;[autoSwitch sendActionsForControlEvents:UIControlEventValueChanged];
    [nativePlayer playerWillLoopPlaying:nil];Check(nativeFeed.advances==0&&nativePlayer.loops==1,[L stringByAppendingString:@" OFF keeps original native video looping"]);
    autoSwitch.on=YES;[autoSwitch sendActionsForControlEvents:UIControlEventValueChanged];Apply(w);
    Check([NSUserDefaults.standardUserDefaults boolForKey:@"tt.extra.autoScroll"]&&autoSwitch.on,[L stringByAppendingString:@" ON persists across rail redraw"]);
    Check(nativeFeed.advances==0,[L stringByAppendingString:@" enabling does not skip unfinished video"]);
    [nativePlayer playerWillLoopPlaying:nil];Check(nativeFeed.advances==1&&nativePlayer.loops==1,[L stringByAppendingString:@" end-of-video advances using native scrollToNextVideo"]);
    nativePlayer.container.parentViewController=[AWENewFeedTableViewController new];
    [nativePlayer playerWillLoopPlaying:nil];Check(nativePlayer.loops==2,[L stringByAppendingString:@" detached feed does not advance"]);
    void (*restore)(UIWindow *)=dlsym(RTLD_DEFAULT,"TTReference69Restore");
    // The production library is RTLD_LOCAL, resolve through its original handle.
    void *loaded=dlopen([NSBundle.mainBundle pathForResource:@"After" ofType:@"dylib"].UTF8String,RTLD_NOW);
    restore=dlsym(loaded,"TTReference69Restore");if(restore)restore(w);Apply(w);surface=Find(root,@"reelsv2.surface");
    autoSwitch=(id)Find(root,@"reelsv2.autoScroll");Check(autoSwitch.on,[L stringByAppendingString:@" persisted ON survives full overlay recreation"]);
    autoSwitch.on=NO;[autoSwitch sendActionsForControlEvents:UIControlEventValueChanged];Apply(w);
    Check(![NSUserDefaults.standardUserDefaults boolForKey:@"tt.extra.autoScroll"],[L stringByAppendingString:@" OFF persists too"]);
    NSArray *ids=@[@"home",@"friends",@"create",@"inbox",@"profile"];
    CGFloat lastX=-1;BOOL ordered=YES;for(NSString *i in ids){UIView *t=Find(root,[@"reelsv2." stringByAppendingString:i]);CGFloat x=CGRectGetMidX(WR(t));if(!t||x<=lastX)ordered=NO;lastX=x;}
    Check(ordered,[L stringByAppendingString:@" bar order physical LTR: Home, Friends, Create, Inbox, Profile"]);
    UIView *like=Find(root,@"reelsv2.like");Check(CGRectGetMidX(WR(like))>W*.85,[NSString stringWithFormat:@"%@ side rail on the right (like midX=%.0f)",L,CGRectGetMidX(WR(like))]);
    Check(fabs(CGRectGetMidX(WR(Find(root,@"reelsv2.creator")))-CGRectGetMidX(WR(like)))<1&&fabs(CGRectGetMidX(WR(Find(root,@"reelsv2.autoPanel")))-CGRectGetMidX(WR(like)))<1,[L stringByAppendingString:@" creator, switch, and Like share one visible action rail"]);
    CGRect dock=WR(Find(root,@"reelsv2.dock"));
    Check(fabs(dock.size.width-(W-44*W/430))<1&&fabs(dock.size.height-60*W/430)<1&&fabs(dock.origin.x-22*W/430)<1,[NSString stringWithFormat:@"%@ bar geometry %.0fx%.0f at x=%.0f",L,dock.size.width,dock.size.height,dock.origin.x]);
    Check(CGRectGetMinX(WR(Find(root,@"reelsv2.header.create")))<CGRectGetMinX(WR(Find(root,@"reelsv2.header.search"))),[L stringByAppendingString:@" header + on the left, search on the right"]);
    for(NSString *i in ids){[gTaps removeAllObjects];Tap(root,[@"reelsv2." stringByAppendingString:i]);
        Check(gTaps.count==1&&[gTaps.lastObject isEqualToString:i],[NSString stringWithFormat:@"%@ bar %@ opens native %@ (got %@)",L,i,i,[gTaps componentsJoinedByString:@","]]);}
    NSDictionary *rail=@{@"like":@"like",@"comment":@"comment",@"repost":@"share",@"send":@"share",@"menu":@"longpress"};
    for(NSString *k in rail){[gTaps removeAllObjects];Tap(root,[@"reelsv2." stringByAppendingString:k]);
        Check([gTaps.lastObject isEqualToString:rail[k]],[NSString stringWithFormat:@"%@ rail %@ -> native %@ (got %@)",L,k,rail[k],gTaps.lastObject]);}
    // Menu: TikTok's original long-press panel, never the share sheet; hidden when absent.
    UIView *menu=Find(root,@"reelsv2.menu"),*send=Find(root,@"reelsv2.send");
    Check(!menu.hidden&&[DebugLog() containsString:@"reelsv2 menu=native-longpress"],[L stringByAppendingString:@" menu opens TikTok's native long-press panel (log menu=native-longpress)"]);
    Check([DebugLog() containsString:@"fired=1"]&&![DebugLog() containsString:@"TT48GestureObserver"],[L stringByAppendingString:@" menu fires only TikTok's handler (no tweak observers)"]);
    CGFloat sendY=CGRectGetMinY(WR(send));
    for(int i=0;i<3;i++)for(UIView *v in gFeedCells[i].subviews)for(UIGestureRecognizer *g in v.gestureRecognizers)g.enabled=NO;
    Apply(w);
    Check(menu.hidden&&!send.hidden&&CGRectGetMinY(WR(send))>sendY+1&&[DebugLog() containsString:@"reelsv2 menu=hidden"],[NSString stringWithFormat:@"%@ menu hidden without a native long-press (rail collapses to 4, send %.0f->%.0f)",L,sendY,CGRectGetMinY(WR(send))]);
    for(int i=0;i<3;i++)for(UIView *v in gFeedCells[i].subviews)for(UIGestureRecognizer *g in v.gestureRecognizers)g.enabled=YES;
    Apply(w);Check(!menu.hidden&&fabs(CGRectGetMinY(WR(send))-sendY)<1,[L stringByAppendingString:@" menu returns when the long-press is back"]);
    // Crisp white icons: solid white original-rendered glyphs.
    UIImageView *likeIcon=nil;for(UIView *v in like.subviews)if([v isKindOfClass:UIImageView.class]&&((UIImageView *)v).image)likeIcon=(id)v;
    Check(likeIcon.image.renderingMode==UIImageRenderingModeAlwaysOriginal&&likeIcon.layer.shadowOpacity>=.3,[L stringByAppendingString:@" rail icons solid white with dark shadow"]);
    [gTaps removeAllObjects];Tap(root,@"reelsv2.header.search");Check([gTaps.lastObject isEqualToString:@"search"],[L stringByAppendingString:@" header search -> native search"]);
    Check([gBar.layer.mask.name isEqualToString:@"rr69.mask"],[L stringByAppendingString:@" native tab bar hidden"]);
    BOOL rails=YES;for(int i=0;i<3;i++)for(UIView *v in gFeedCells[i].subviews){NSString *n=NSStringFromClass(v.class);if(([n isEqualToString:@"TTKFeedRightInteractionStackView"]||[n isEqualToString:@"AWEPlayInteractionMusicView"])&&![v.layer.mask.name isEqualToString:@"rr69.mask"])rails=NO;}
    Check(rails,[L stringByAppendingString:@" every native rail and music disc hidden (all cells)"]);
    Check([gFake.layer.mask.name isEqualToString:@"rr69.mask"],[L stringByAppendingString:@" TTKFakeTabBar hidden"]);
    UIView *player=nil;for(UIView *v in gFeedCells[0].subviews)if([v isKindOfClass:TTPlayerView.class])player=v;
    UIView *author=nil;for(UIView *v in gFeedCells[0].subviews)if([NSStringFromClass(v.class) isEqualToString:@"AWEPlayInteractionAuthorView"])author=v;
    Check(CGRectGetMaxX(WR(author))<=CGRectGetMinX(WR(Find(root,@"reelsv2.rail")))+1,[NSString stringWithFormat:@"%@ caption kept left of the rail (caption maxX=%.0f, rail minX=%.0f)",L,CGRectGetMaxX(WR(author)),CGRectGetMinX(WR(Find(root,@"reelsv2.rail")))]);
    Check(fabs(CGRectGetMaxY(WR(player))-H)<1&&CGRectGetWidth(WR(player))>=W-1,[NSString stringWithFormat:@"%@ feed video fills the screen behind the bar (player %.0f..%.0f)",L,CGRectGetMinY(WR(player)),CGRectGetMaxY(WR(player))]);
    // Scroll modes.
    UIView *dockV=Find(root,@"reelsv2.dock"),*railV=Find(root,@"reelsv2.rail"),*circle=Find(root,@"reelsv2.expand");
    for(NSInteger m=0;m<5;m++){
        SetMode(m);StopScroll();gFeed.contentOffset=CGPointMake(0,H*.5);Apply(w);Spin(.6);
        ScrollEvents(20,1.5);Spin(.15);ScrollEvents(10,1.5);Spin(.05);
        CALayer *dp=dockV.layer.presentationLayer?:dockV.layer;(void)dp;
        CGAffineTransform t=dockV.transform,rt=railV.transform;
        BOOL ok=NO;NSString *what=@"";
        switch(m){
            case 0:ok=CGAffineTransformIsIdentity(t)&&CGAffineTransformIsIdentity(rt)&&dockV.alpha==1&&fabs(dockV.bounds.size.width-dock.size.width)<1;what=@"Default: fixed, no motion";break;
            case 1:ok=fabs(t.a-.84)<.01&&fabs(rt.a-.84)<.01;what=@"Slight shrink: bar and rail scale 0.84 on scroll down";break;
            case 2:ok=fabs(dockV.bounds.size.width-dockV.bounds.size.height)<1&&circle.alpha==1&&fabs(rt.a-.84)<.01;what=@"Single button: circle with selected tab";break;
            case 3:ok=dockV.alpha==0&&t.ty>0&&railV.alpha==0&&rt.tx>0;what=@"Hide: bar slides down, rail slides out";break;
            case 4:ok=fabs(dockV.alpha-.3)<.01&&fabs(railV.alpha-.3)<.01&&CGAffineTransformIsIdentity(t);what=@"Transparent: alpha 0.3 while scrolling";break;}
        Check(ok,[NSString stringWithFormat:@"%@ mode %ld %@",L,(long)m,what]);
        UIView *autoPanel=Find(root,@"reelsv2.autoPanel");creator=Find(root,@"reelsv2.creator");
        Check(fabs(autoPanel.alpha-railV.alpha)<.01&&fabs(creator.alpha-railV.alpha)<.01&&CGAffineTransformEqualToTransform(autoPanel.transform,rt)&&CGAffineTransformEqualToTransform(creator.transform,rt),[NSString stringWithFormat:@"%@ mode %ld includes switch and creator",L,(long)m]);
        if(m==3)Check(!autoPanel.userInteractionEnabled&&!creator.userInteractionEnabled,[L stringByAppendingString:@" hidden auto-scroll and creator cannot take touches"]);
        StopScroll();Spin(.9);
        BOOL back=CGAffineTransformIsIdentity(dockV.transform)&&dockV.alpha==1&&fabs(dockV.bounds.size.width-dock.size.width)<1;
        if(m==3){Check(!back,[L stringByAppendingString:@" mode 3 Hide stays hidden after scrolling stops"]);gFeed.fakeDragging=YES;ScrollEvents(3,-2);StopScroll();Spin(.8);back=CGAffineTransformIsIdentity(dockV.transform)&&dockV.alpha==1;Check(back,[L stringByAppendingString:@" mode 3 Hide returns on scroll up"]);}
        else Check(back,[NSString stringWithFormat:@"%@ mode %ld returns to full size when scrolling stops",L,(long)m]);
        if(m==1||m==2){gFeed.fakeDragging=YES;ScrollEvents(6,1.5);ScrollEvents(3,-2);Spin(.6);
            Check(CGAffineTransformIsIdentity(dockV.transform)&&fabs(dockV.bounds.size.width-dock.size.width)<1,[NSString stringWithFormat:@"%@ mode %ld returns on scroll up",L,(long)m]);StopScroll();Spin(.4);}
    }
    // Single button: tap expands.
    SetMode(2);Apply(w);ScrollEvents(12,1.5);Spin(.6);Tap(root,@"reelsv2.expand");Spin(.7);
    Check(fabs(dockV.bounds.size.width-dock.size.width)<1,[L stringByAppendingString:@" single-button circle tap expands the bar"]);StopScroll();SetMode(0);Spin(.5);
    // Double tap Home: back to top and TikTok's own home re-tap.
    gFeed.contentOffset=CGPointMake(0,H);Apply(w);[gTaps removeAllObjects];Tap(root,@"reelsv2.home");Spin(.1);Tap(root,@"reelsv2.home");Spin(.9);
    Check(gFeed.contentOffset.y<1&&gTaps.count==2,[NSString stringWithFormat:@"%@ double-tap Home scrolls to top (y=%.0f) and re-taps native Home (%lu)",L,gFeed.contentOffset.y,(unsigned long)gTaps.count]);
    // Solid background.
    SetBg(1);Apply(w);UIVisualEffectView *glass=nil;for(UIView *v in dockV.subviews)if([v isKindOfClass:UIVisualEffectView.class])glass=(id)v;
    Check(glass.effect==nil,[L stringByAppendingString:@" Solid background replaces glass with #181C1F"]);SetBg(0);Apply(w);
    Check(glass.effect!=nil,[NSString stringWithFormat:@"%@ Glass background effect=%@",L,NSStringFromClass(glass.effect.class)]);
    // Settings block.
    Class header=NSClassFromString(@"RR69SettingsHeader");UIView *h=[[header alloc] initWithFrame:CGRectMake(0,0,W,268)];[h layoutIfNeeded];
    UISegmentedControl *scroll=(id)Find(h,@"reference69.scrollMode"),*bg=(id)Find(h,@"reference69.barBackground");
    NSArray *expect=gRTL?@[@"افتراضي",@"تصغير خفيف",@"زر واحد",@"إخفاء",@"شفاف"]:@[@"Default",@"Slight shrink",@"Single button",@"Hide",@"Transparent"];
    BOOL titles=scroll.numberOfSegments==5;for(NSUInteger i=0;i<5&&titles;i++)titles=[[scroll titleForSegmentAtIndex:i] isEqualToString:expect[i]];
    Check(titles,[L stringByAppendingString:@" Bar on scroll: 5 localized options"]);
    Check(bg.numberOfSegments==2,[L stringByAppendingString:@" Bar background: 2 options"]);
    Check(h.effectiveUserInterfaceLayoutDirection==UIUserInterfaceLayoutDirectionLeftToRight&&scroll.semanticContentAttribute==UISemanticContentAttributeForceLeftToRight,[L stringByAppendingString:@" settings forced LTR"]);
    scroll.selectedSegmentIndex=3;[scroll sendActionsForControlEvents:UIControlEventValueChanged];
    Check([NSUserDefaults.standardUserDefaults integerForKey:@"tt.reference69.scrollMode"]==3,[L stringByAppendingString:@" scroll option persists"]);
    bg.selectedSegmentIndex=1;[bg sendActionsForControlEvents:UIControlEventValueChanged];
    Check([NSUserDefaults.standardUserDefaults integerForKey:@"tt.reference69.barBackground"]==1,[L stringByAppendingString:@" background option persists"]);
    SetMode(0);SetBg(0);
    UIViewController *appearance=AppearanceController();appearance.modalPresentationStyle=UIModalPresentationOverFullScreen;
    [appearance loadViewIfNeeded];
    __block BOOL appearancePresented=NO;
    [w.rootViewController presentViewController:appearance animated:NO completion:^{appearancePresented=YES;}];
    NSDate *presentationDeadline=[NSDate dateWithTimeIntervalSinceNow:15];
    while(!appearancePresented&&presentationDeadline.timeIntervalSinceNow>0)Spin(.05);
    Check(appearancePresented,[L stringByAppendingString:@" appearance presentation completes before interaction"]);
    UIView *animatedPanel=[appearance valueForKey:@"panel"];
    NSDate *entranceDeadline=[NSDate dateWithTimeIntervalSinceNow:10];
    while(animatedPanel.layer.animationKeys.count&&entranceDeadline.timeIntervalSinceNow>0)Spin(.05);
    Check(animatedPanel!=nil&&animatedPanel.window==w&&animatedPanel.layer.animationKeys.count==0,[L stringByAppendingString:@" appearance entrance animation settles before physical interaction"]);
    [appearance.view layoutIfNeeded];Spin(.1);
    UIView *sheet=Find(appearance.view,@"appearance.sheet");
    UIButton *close=[appearance valueForKey:@"closeButton"];UILabel *appearanceTitle=[appearance valueForKey:@"pageTitle"];
    CGRect closeRect=[close convertRect:close.bounds toView:w],titleRect=[appearanceTitle convertRect:appearanceTitle.bounds toView:w],sheetRect=[sheet convertRect:sheet.bounds toView:w];
    Check(CGRectGetMidX(closeRect)<CGRectGetMidX(sheetRect)&&fabs(CGRectGetMidX(titleRect)-CGRectGetMidX(sheetRect))<2&&appearanceTitle.textAlignment==NSTextAlignmentCenter,[L stringByAppendingString:@" presented sheet centers title and keeps round X physically left in RTL"]);
    UIView *closeHit=[w hitTest:CGPointMake(CGRectGetMidX(closeRect),CGRectGetMidY(closeRect)) withEvent:nil];
    Log(@"CLOSE hit=%@ close=%@ header=%@ panel=%@ view=%@ animations=%@",closeHit,close,close.superview,sheet,appearance.view,((UIView *)[appearance valueForKey:@"panel"]).layer.animationKeys);
    Check(closeHit==close||[closeHit isDescendantOfView:close],[L stringByAppendingString:@" physical sheet hit-test reaches close button"]);

    Check([sheet isKindOfClass:UIVisualEffectView.class]&&((UIVisualEffectView *)sheet).effect!=nil,[L stringByAppendingString:@" real appearance sheet uses live glass material"]);
    Class glassType=NSClassFromString(@"UIGlassEffect");
    Check(!glassType||[((UIVisualEffectView *)sheet).effect isKindOfClass:glassType],[L stringByAppendingString:@" appearance uses native Liquid Glass when the runtime supports it"]);

    UISegmentedControl *appearanceScroll=(id)Find(appearance.view,@"reference69.scrollMode"),*appearanceBg=(id)Find(appearance.view,@"reference69.barBackground");
    Check(appearanceScroll.numberOfSegments==5&&appearanceBg.numberOfSegments==2,[L stringByAppendingString:@" redesigned appearance keeps scroll and background options"]);
    BOOL fits=YES;CGFloat segmentWidth=appearanceScroll.bounds.size.width/5.0;
    for(NSUInteger index=0;index<5;index++){
        NSString *caption=[appearanceScroll titleForSegmentAtIndex:index];
        CGFloat textWidth=[caption sizeWithAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold]}].width;
        Log(@"FIT %@ caption=%@ text=%.2f available=%.2f",L,caption,textWidth,segmentWidth);
        if(textWidth+12>segmentWidth)fits=NO;
    }
    Check(fits,[L stringByAppendingString:@" all five appearance scroll option titles fit without ellipsis"]);

    appearanceScroll.selectedSegmentIndex=4;[appearanceScroll sendActionsForControlEvents:UIControlEventValueChanged];
    appearanceBg.selectedSegmentIndex=1;[appearanceBg sendActionsForControlEvents:UIControlEventValueChanged];
    Check([NSUserDefaults.standardUserDefaults integerForKey:@"tt.reference69.scrollMode"]==4&&[NSUserDefaults.standardUserDefaults integerForKey:@"tt.reference69.barBackground"]==1,[L stringByAppendingString:@" redesigned material pickers preserve callbacks"]);
    UISwitch *autoToggle=(id)Find(appearance.view,@"appearance.autoScroll");autoToggle.on=YES;[autoToggle sendActionsForControlEvents:UIControlEventValueChanged];
    Check(autoToggle&&[NSUserDefaults.standardUserDefaults boolForKey:@"tt.extra.autoScroll"],[L stringByAppendingString:@" appearance auto-scroll toggle persists existing native pipeline setting"]);
    autoToggle.on=NO;[autoToggle sendActionsForControlEvents:UIControlEventValueChanged];
    Check(Find(appearance.view,@"appearance.downloadImage")&&Find(appearance.view,@"appearance.viewImage"),[L stringByAppendingString:@" grouped image buttons preserve both icon import entry points"]);
    UIButton *more=(id)Find(appearance.view,@"appearance.more");[more sendActionsForControlEvents:UIControlEventTouchUpInside];
    UIStackView *advanced=[appearance valueForKey:@"appearanceAdvanced"];
    Check(advanced&&advanced.superview&&advanced.arrangedSubviews.count>5,[L stringByAppendingString:@" all legacy appearance settings remain accessible"]);
    [more sendActionsForControlEvents:UIControlEventTouchUpInside];Check(advanced.superview==nil,[L stringByAppendingString:@" collapsed advanced controls are detached without zero-height conflicts"]);
    UIButton *download=(id)Find(appearance.view,@"appearance.downloadImage");
    NSArray *actions=[download actionsForTarget:appearance forControlEvent:UIControlEventTouchUpInside];
    Check([actions containsObject:@"changeToolIcon:"]&&download.tag==1221,[L stringByAppendingString:@" custom image row retains original native picker action and download tag"]);
    for(NSString *identifier in @[@"appearance.downloadImage",@"appearance.viewImage"]){
        UIButton *button=(id)Find(appearance.view,identifier);Log(@"ICON before %@ button=%@ tag=%ld presenting=%@ presented=%@",identifier,button,(long)button.tag,appearance.presentingViewController,appearance.presentedViewController);[button sendActionsForControlEvents:UIControlEventTouchUpInside];Spin(.8);
        UIAlertController *menu=(id)appearance.presentedViewController;
        BOOL original=[menu isKindOfClass:UIAlertController.class]&&menu.actions.count==4;
        NSString *expected=[identifier isEqualToString:@"appearance.downloadImage"]?@"Joker · أيقونة التنزيل":@"Joker · أيقونة العين";
        Log(@"ICON after %@ menu=%@ title=%@ actions=%lu expected=%@",identifier,menu,menu.title,(unsigned long)menu.actions.count,expected);
        Check(original&&[menu.title isEqualToString:expected],[L stringByAppendingFormat:@" %@ opens original photo/file/reset picker menu",identifier]);
        __block BOOL dismissed=NO;[menu dismissViewControllerAnimated:NO completion:^{dismissed=YES;}];
        for(NSUInteger wait=0;wait<40&&!dismissed;wait++)Spin(.05);
        Check(dismissed&&appearance.presentedViewController==nil,[L stringByAppendingFormat:@" %@ picker dismissal completes before next action",identifier]);
    }
    [close sendActionsForControlEvents:UIControlEventTouchUpInside];Spin(.8);
    Check(appearance.presentingViewController==nil,[L stringByAppendingString:@" physical close button action dismisses the appearance sheet"]);
    SetMode(0);SetBg(0);
}

#pragma mark - States for screenshots
static void RunState(UIWindow *w){
    NSString *lang=gRTL?@"ar":@"en";NSString *name=[NSString stringWithFormat:@"%@-%@-%@",gTweak,lang,gState];
    NSDictionary *modes=@{@"idle":@0,@"idle-solid":@0,@"scroll-default":@0,@"scroll-shrink":@1,@"scroll-single":@2,@"scroll-hide":@3,@"scroll-transparent":@4,@"settings":@0};
    SetMode([modes[gState] integerValue]);SetBg([gState isEqualToString:@"idle-solid"]?1:0);
    [NSUserDefaults.standardUserDefaults setBool:[gState isEqualToString:@"auto-on"] forKey:@"tt.extra.autoScroll"];
    gFeed.contentOffset=CGPointZero;Apply(w);Spin(.6);Apply(w);
    if([gState isEqualToString:@"settings"]){
        UIViewController *settings=AppearanceController();settings.modalPresentationStyle=UIModalPresentationOverFullScreen;
        [w.rootViewController presentViewController:settings animated:NO completion:nil];Spin(1);
        [settings.view setNeedsLayout];[settings.view layoutIfNeeded];Spin(.3);
    }
    if([gState hasPrefix:@"scroll"]){
        // Keep a continuous downward drag going so the scrolling state is on screen.
        gFeed.fakeDragging=YES;__block NSUInteger n=0;
        [NSTimer scheduledTimerWithTimeInterval:.1 repeats:YES block:^(NSTimer *t){CGPoint o=gFeed.contentOffset;o.y+=.6;if(n++<120)gFeed.contentOffset=o;}];
        Spin(1.2);
    }
    Shot(w,name);Ready(name);Spin(6);exit(0);
}

@interface FixtureApp:UIResponder<UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation FixtureApp
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    NSArray *args=NSProcessInfo.processInfo.arguments;
    for(NSUInteger i=0;i+1<args.count;i++){if([args[i] isEqual:@"--state"])gState=args[i+1];if([args[i] isEqual:@"--tweak"])gTweak=args[i+1];}
    BOOL test=[args containsObject:@"--test"];
    gRTL=UIApplication.sharedApplication.userInterfaceLayoutDirection==UIUserInterfaceLayoutDirectionRightToLeft;
    Log(@"fixture tweak=%@ state=%@ rtl=%d lang=%@",gTweak,gState,gRTL,NSLocale.preferredLanguages.firstObject);
    if(gRTL){Method m=class_getInstanceMethod(UIView.class,@selector(setFrame:));gSetFrame=method_getImplementation(m);method_setImplementation(m,(IMP)RTLSetFrame);}
    gTaps=[NSMutableArray new];gRecorder=[FixtureRecorder new];
    if(test)[NSFileManager.defaultManager removeItemAtPath:[Docs() stringByAppendingPathComponent:@"joker_debug.txt"] error:nil];
    NSUserDefaults *d=NSUserDefaults.standardUserDefaults;
    [d setBool:YES forKey:@"tt.interface.pickerTikTokAlaaMigrated"];[d setInteger:1 forKey:@"tt.interface.style"];[d setBool:YES forKey:@"tt.reference69.enabled"];[d setBool:YES forKey:@"tt.reference69.migrated"];[d setBool:YES forKey:@"alaa_tt_glass_enabled"];
    self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    self.window.rootViewController=BuildTikTok(self.window);[self.window makeKeyAndVisible];
    NSString *dylib=[NSBundle.mainBundle pathForResource:[gTweak isEqual:@"before"]?@"Before":@"After" ofType:@"dylib"];
    void *h=dlopen(dylib.UTF8String,RTLD_NOW);if(!h){Log(@"FAIL dlopen %s",dlerror());exit(2);}
    gApply=dlsym(h,"TTReference69Apply");Log(@"dylib %@ apply=%p",dylib.lastPathComponent,gApply);
    UIWindow *w=self.window;
    // An NSTimer (run-loop source), not dispatch_after: the tweak's own dispatch_after
    // stop-detection must be able to run while the test spins the run loop.
    [NSTimer scheduledTimerWithTimeInterval:.8 repeats:NO block:^(NSTimer *timer){
        // Rebuild after dlopen so every hook sees the native views appear.
        w.rootViewController=BuildTikTok(w);Spin(.3);
        if(test){
            for(NSNumber *legacy in @[@1,@2]){
                [d removeObjectForKey:@"tt.interface.pickerTikTokAlaaMigrated"];
                [d setInteger:legacy.integerValue forKey:@"tt.interface.style"];AppearancePicker();
                Check([d integerForKey:@"tt.interface.style"]==0,@"legacy Instagram/Facebook preference migrates to TikTok");
            }
            [d removeObjectForKey:@"tt.interface.pickerTikTokAlaaMigrated"];
            [d setInteger:3 forKey:@"tt.interface.style"];AppearancePicker();
            Check([d integerForKey:@"tt.interface.style"]==3,@"saved Alaa preference survives migration");
            UISegmentedControl *choices=AppearancePicker();
            Check(choices.numberOfSegments==2&&[[choices titleForSegmentAtIndex:0] isEqualToString:@"TikTok"]&&[[choices titleForSegmentAtIndex:1] isEqualToString:@"Alaa"],@"real appearance picker contains only TikTok and Alaa");
            Check(choices.selectedSegmentIndex==1,@"saved Alaa renders selected second segment");
            choices.selectedSegmentIndex=1;
            [choices sendActionsForControlEvents:UIControlEventValueChanged];
            Check([d integerForKey:@"tt.interface.style"]==3,@"Alaa picker index one retains style value three");
            choices.selectedSegmentIndex=0;
            [choices sendActionsForControlEvents:UIControlEventValueChanged];
            Check([d integerForKey:@"tt.interface.style"]==0,@"TikTok picker index zero selects native style");
            [d setInteger:1 forKey:@"tt.interface.style"];Apply(w);Spin(.3);
            RunTests(w);
            gLabelsMode=1;w.rootViewController=BuildTikTok(w);Spin(.3);Apply(w);NSArray *ids=@[@"home",@"friends",@"inbox",@"profile"];BOOL ok=YES;
            for(NSString *i in ids){[gTaps removeAllObjects];Tap(w.rootViewController.view,[@"reelsv2." stringByAppendingString:i]);if(![gTaps.lastObject isEqualToString:i])ok=NO;}
            Check(ok,[NSString stringWithFormat:@"%@ unknown tab labels still map by TTKFakeTabBar titles",gRTL?@"AR":@"EN"]);
            Log(@"RESULT %@ fails=%d",gRTL?@"AR":@"EN",gFails);exit(gFails?1:0);}
        RunState(w);
    }];
    return YES;
}
@end
int main(int argc,char *argv[]){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(FixtureApp.class));}}
