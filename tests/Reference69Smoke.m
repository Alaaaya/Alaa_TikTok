#import <UIKit/UIKit.h>
#import <dlfcn.h>
#import <signal.h>
#import <execinfo.h>
#import <unistd.h>
static void CrashTrace(int sig){const char marker[]="FAIL Reference69 fatal signal, native stack follows\n";write(STDERR_FILENO,marker,sizeof(marker)-1);void *frames[80];int count=backtrace(frames,80);backtrace_symbols_fd(frames,count,STDERR_FILENO);signal(sig,SIG_DFL);raise(sig);}
#import <UIKit/UIGestureRecognizerSubclass.h>
@interface AWEFeedScrollView:UIScrollView @end
@implementation AWEFeedScrollView
- (BOOL)isDragging{return YES;}
@end
@interface AWECommentFeedScrollView:AWEFeedScrollView @end
@implementation AWECommentFeedScrollView @end
@interface TTKTabBar:UIView @end
@implementation TTKTabBar
- (void)layoutSubviews {[super layoutSubviews];NSUInteger i=0;for(UIView *v in self.subviews)if([v isKindOfClass:UIControl.class]){v.frame=CGRectMake(self.bounds.size.width*i/5,0,self.bounds.size.width/5,49);i++;}}
@end
@interface TTKTabBarButton:UIControl @end
@implementation TTKTabBarButton @end
@interface AWETabBarPlusButton:UIControl @end
@implementation AWETabBarPlusButton @end
@interface TTKSearchEntranceButton:UIControl @end
@implementation TTKSearchEntranceButton @end
@interface TTKFeedRightInteractionStackView:UIView @end
@implementation TTKFeedRightInteractionStackView @end
@interface AWEFeedVideoButton:UIControl
@property(nonatomic,copy) NSString *imageNameString;
@end
@implementation AWEFeedVideoButton @end
@interface AWEPlayInteractionMusicView:UIView @end
@implementation AWEPlayInteractionMusicView @end
// NSLog uses asynchronous system logging and can lose the final assertion at
// process exit. CI consumes the attached console, so write its proof directly.
static void FixtureLog(NSString *format,...){va_list args;va_start(args,format);NSString *text=[[NSString alloc] initWithFormat:format arguments:args];va_end(args);fprintf(stderr,"%s\n",text.UTF8String);fflush(stderr);}
static void Assert(BOOL ok,NSString *message){if(!ok){FixtureLog(@"FAIL %@",message);exit(1);}FixtureLog(@"PASS %@",message);}
static UIView *Find(UIView *v,NSString *name){if([v.accessibilityLabel isEqual:name]||[v.accessibilityIdentifier isEqual:name])return v;for(UIView *c in v.subviews){UIView *f=Find(c,name);if(f)return f;}return nil;}
// This native fixture class exists before dlopen, so the production Logos hook
// attaches exactly as it does to the separately signed settings implementation.
@interface TikDogSettingsViewController:UITableViewController
@property(nonatomic) NSUInteger originalAppearances;
@end
@implementation TikDogSettingsViewController
- (void)viewWillAppear:(BOOL)animated{[super viewWillAppear:animated];self.originalAppearances++;}
@end
static void SettingsTest(NSString *mode){
    NSUserDefaults *defaults=NSUserDefaults.standardUserDefaults;
    BOOL fresh=[mode isEqual:@"--settings-default"];
    if(fresh){[defaults removeObjectForKey:@"tt.reference69.enabled"];[defaults removeObjectForKey:@"tt.reference69.scrollMode"];}
    TikDogSettingsViewController *controller=[TikDogSettingsViewController new];
    [controller loadViewIfNeeded];
    UIView *original=[[UIView alloc] initWithFrame:CGRectMake(0,0,390,37)];
    UITableView *table=controller.tableView;table.tableHeaderView=original;
    id dataSource=table.dataSource,delegate=table.delegate;
    [controller viewWillAppear:NO];
    UIView *header=table.tableHeaderView;
    UISwitch *toggle=(id)Find(header,@"reference69.enabled");
    Assert([toggle isKindOfClass:UISwitch.class],@"69 native TikDog hook attaches real settings switch");
    Assert(controller.originalAppearances==1,@"69 original settings appearance called exactly once");
    Assert(original.superview==header,@"69 native original header preserved after table replacement");
    Assert(table.dataSource==dataSource&&table.delegate==delegate,@"69 TikDog native cells and delegates preserved");
    BOOL expected=![mode isEqual:@"--settings-off-relaunch"];
    Assert(toggle.on==expected,fresh?@"69 switch defaults ON with no stored key":@"69 settings value survives process relaunch");
    [controller viewWillAppear:NO];
    Assert(table.tableHeaderView==header&&controller.originalAppearances==2,@"69 settings attach is idempotent");
    if(fresh||!expected){
        toggle.on=!fresh;[toggle sendActionsForControlEvents:UIControlEventValueChanged];
        Assert([[defaults objectForKey:@"tt.reference69.enabled"] boolValue]==toggle.on,@"69 real valueChanged action persists switch state");
        [controller viewWillAppear:NO];
        Assert(toggle.on==!fresh,@"69 reopening native settings retains changed switch");
    }
    UISegmentedControl *picker=(id)Find(header,@"reference69.scrollMode");
    Assert([picker isKindOfClass:UISegmentedControl.class]&&picker.numberOfSegments==3,@"69 exactly one three-option scroll picker");
    NSInteger expectedMode=(fresh||[mode isEqual:@"--settings-zero-relaunch"])?0:([mode isEqual:@"--settings-off-relaunch"]?1:2);
    Assert(picker.selectedSegmentIndex==expectedMode,@"69 default no effect and all modes survive independent relaunch");
    BOOL master=toggle.on;
    picker.selectedSegmentIndex=(expectedMode+1)%3;[picker sendActionsForControlEvents:UIControlEventValueChanged];
    [controller viewWillAppear:NO];
    Assert(picker.selectedSegmentIndex==(expectedMode+1)%3&&toggle.on==master,@"69 scroll picker persists without changing master switch");
    if([mode isEqual:@"--settings-on-relaunch"]){
        for(id invalid in @[@"1",@YES,@(-1),@(3),@(1.5),[NSArray new],[NSDictionary new]]){
            [defaults setObject:invalid forKey:@"tt.reference69.scrollMode"];[controller viewWillAppear:NO];
            Assert(picker.selectedSegmentIndex==0,@"69 malformed scroll preference restores default no effect");
        }
        [defaults removeObjectForKey:@"tt.reference69.scrollMode"];[controller viewWillAppear:NO];
        Assert(picker.selectedSegmentIndex==0,@"69 missing scroll preference is no effect");
        [defaults setInteger:0 forKey:@"tt.reference69.scrollMode"];
    }
    // Exercise the production standalone settings page, not the optional external hook.
    UIViewController *standalone=[NSClassFromString(@"TTGSettingsController") new];
    [standalone loadViewIfNeeded];
    NSMethodSignature *sig=[standalone methodSignatureForSelector:NSSelectorFromString(@"showCategory:animated:")];
    Assert(sig!=nil,@"69 standalone appearance page exists without external settings dependency");
    NSInvocation *inv=[NSInvocation invocationWithMethodSignature:sig];inv.target=standalone;inv.selector=NSSelectorFromString(@"showCategory:animated:");
    NSInteger appearance=4;BOOL animate=NO;[inv setArgument:&appearance atIndex:2];[inv setArgument:&animate atIndex:3];[inv invoke];
    UIView *standaloneSettings=Find(standalone.view,@"reference69.standalone.settings");
    UISegmentedControl *standalonePicker=(id)Find(standaloneSettings,@"reference69.scrollMode");
    Assert(standaloneSettings&&standalonePicker.numberOfSegments==3,@"69 standalone native page exposes all three scroll options");
    NSInteger saved=[defaults integerForKey:@"tt.reference69.scrollMode"];
    Assert(standalonePicker.selectedSegmentIndex==saved,@"69 standalone settings reads persisted mode");
    standalonePicker.selectedSegmentIndex=(saved+1)%3;[standalonePicker sendActionsForControlEvents:UIControlEventValueChanged];
    Assert([defaults integerForKey:@"tt.reference69.scrollMode"]==(saved+1)%3,@"69 standalone picker action persists mode");
    [defaults setInteger:saved forKey:@"tt.reference69.scrollMode"];
    [defaults synchronize];
    FixtureLog(@"PASS Reference69 TikDog settings %@",mode);fflush(stdout);exit(0);
}
static void Shot(UIWindow *w,NSString *name){
    NSString *dir=[NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject stringByAppendingPathComponent:@"shots"];
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:w.bounds.size];
    UIImage *image=[r imageWithActions:^(__unused UIGraphicsImageRendererContext *ctx){[w drawViewHierarchyInRect:w.bounds afterScreenUpdates:YES];}];
    [UIImagePNGRepresentation(image) writeToFile:[dir stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"png"]] atomically:YES];
}
static void ScrollTest(UIWindow *window,NSArray *tabs,void (*apply)(UIWindow *)){
    NSUserDefaults *defaults=NSUserDefaults.standardUserDefaults;
    AWEFeedScrollView *scroll=[[AWEFeedScrollView alloc] initWithFrame:window.rootViewController.view.bounds];
    scroll.contentSize=CGSizeMake(scroll.bounds.size.width,scroll.bounds.size.height*4);scroll.userInteractionEnabled=NO;
    [window.rootViewController.view insertSubview:scroll atIndex:0];
    UIView *surface=Find(window,@"reference69.surface");UIView *dock=Find(surface,@"reference69.dock");
    id state=[surface valueForKey:@"owner"];
    [defaults removeObjectForKey:@"tt.reference69.scrollMode"];apply(window);
    scroll.contentOffset=CGPointMake(0,40);
    Assert(CGAffineTransformIsIdentity(dock.transform)&&fabs(dock.bounds.size.width-(surface.bounds.size.width-44))<.1,@"69 default scrolling has NO effect");
    Shot(window,@"69-scroll-default");
    [defaults setInteger:1 forKey:@"tt.reference69.scrollMode"];apply(window);scroll.contentOffset=CGPointMake(0,80);
    Assert(fabs(dock.transform.a-.84)<.001&&fabs(dock.transform.d-.84)<.001,@"69 light mode keeps exact .84 shrink");
    apply(window);Assert(fabs(dock.transform.a-.84)<.001,@"69 light shrink survives relayout");
    Shot(window,@"69-scroll-light");
    [defaults setInteger:2 forKey:@"tt.reference69.scrollMode"];[(UIControl *)tabs[4] setSelected:YES];apply(window);
    scroll.contentOffset=CGPointMake(0,120);
    UIButton *circle=(id)Find(surface,@"reference69.expand");
    Assert(!circle.hidden&&fabs(dock.bounds.size.width-56)<.1&&fabs(dock.bounds.size.height-56)<.1,@"69 down collapses to 56pt circle");
    Assert([circle.accessibilityValue isEqual:@"Profile"]&&circle.currentImage!=nil,@"69 circle carries only selected tab icon");
    for(UIButton *tab in [state valueForKey:@"tabs"])Assert(tab.hidden&&tab.accessibilityElementsHidden,@"69 minimized tabs hidden visually and from accessibility");
    Assert(fabs(CGRectGetMaxX(dock.frame)-(surface.bounds.size.width-22))<.1,@"69 circle is bottom trailing");
    apply(window);Assert(!circle.hidden&&fabs(dock.bounds.size.width-56)<.1,@"69 relayout preserves circle state");
    Shot(window,@"69-scroll-circle");
    CGPoint circlePoint=[circle convertPoint:CGPointMake(28,28) toView:window];
    UIView *circleHit=[window hitTest:circlePoint withEvent:nil];
    FixtureLog(@"69 circle hit diagnostics hit=%@ expected=%@ point=%@ circleFrame=%@ dockFrame=%@ hidden=%d alpha=%g surfaceFrame=%@ ancestry=%@",circleHit,circle,NSStringFromCGPoint(circlePoint),NSStringFromCGRect(circle.frame),NSStringFromCGRect(dock.frame),circle.hidden,circle.alpha,NSStringFromCGRect(surface.frame),surface.superview.subviews);
    FixtureLog(@"69 surface-local hit=%@ dock-local hit=%@",[surface hitTest:[window convertPoint:circlePoint toView:surface] withEvent:nil],[dock hitTest:[window convertPoint:circlePoint toView:dock] withEvent:nil]);
    Assert(circleHit==circle,@"69 physical circle hit never routes native tab");
    scroll.contentOffset=CGPointMake(0,90);Assert(circle.hidden&&dock.bounds.size.width>56,@"69 up expands");
    scroll.contentOffset=CGPointMake(0,130);
    [circle sendActionsForControlEvents:UIControlEventTouchUpInside];Assert(circle.hidden,@"69 tapping circle expands without tab activation");
    // Horizontal, nested and comment list updates cannot drive the feed state.
    scroll.contentOffset=CGPointMake(30,130);Assert(circle.hidden,@"69 horizontal motion ignored");
    AWECommentFeedScrollView *comment=[[AWECommentFeedScrollView alloc] initWithFrame:scroll.bounds];comment.contentSize=scroll.contentSize;
    [window.rootViewController.view insertSubview:comment atIndex:0];comment.contentOffset=CGPointMake(0,40);Assert(circle.hidden,@"69 comments ignored");[comment removeFromSuperview];
    AWEFeedScrollView *nested=[[AWEFeedScrollView alloc] initWithFrame:scroll.bounds];nested.contentSize=scroll.contentSize;[scroll addSubview:nested];nested.contentOffset=CGPointMake(0,40);Assert(circle.hidden,@"69 nested scrolling ignored");[nested removeFromSuperview];
    scroll.contentOffset=CGPointMake(30,170);
    // UIButton may install private recognizers before our passive observer.
    // Exercise the production observer, never an order-dependent UIKit recognizer.
    UIGestureRecognizer *observer=nil;
    for(UIGestureRecognizer *g in circle.gestureRecognizers)if([NSStringFromClass(g.class) isEqual:@"RR69Observer"])observer=g;
    FixtureLog(@"69 circle observers=%@ selected=%@",circle.gestureRecognizers,observer);
    Assert(observer!=nil,@"69 circle passive touch observer exists");
    UITouch *a=[UITouch new],*b=[UITouch new];
    [observer touchesBegan:[NSSet setWithObject:a] withEvent:nil];[observer touchesBegan:[NSSet setWithObject:b] withEvent:nil];
    Assert([[observer valueForKey:@"observing"] boolValue]&&[[state valueForKey:@"tracking"] unsignedIntegerValue]>0,@"69 held circle production observer tracks fingers");
    CGRect held=dock.frame;scroll.contentOffset=CGPointMake(30,140);apply(window);
    Assert(CGRectEqualToRect(held,dock.frame)&&!circle.hidden,@"69 held circle geometry frozen during scroll and relayout");
    [observer touchesEnded:[NSSet setWithObject:a] withEvent:nil];scroll.contentOffset=CGPointMake(30,110);
    Assert(!circle.hidden,@"69 second held finger prevents expansion");
    [observer touchesCancelled:[NSSet setWithObject:b] withEvent:nil];[observer reset];
    [circle sendActionsForControlEvents:UIControlEventTouchUpInside];Assert(circle.hidden,@"69 circle tap expands after all touches end");
    if([NSProcessInfo.processInfo.arguments containsObject:@"--scroll-idle"]){
        [defaults setInteger:1 forKey:@"tt.reference69.scrollMode"];apply(window);scroll.contentOffset=CGPointMake(30,210);
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.12*NSEC_PER_SEC)),dispatch_get_main_queue(),^{scroll.contentOffset=CGPointMake(30,250);});
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.23*NSEC_PER_SEC)),dispatch_get_main_queue(),^{Assert(fabs(dock.transform.a-.84)<.001,@"69 light restore coalesces to latest scroll event");});
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.4*NSEC_PER_SEC)),dispatch_get_main_queue(),^{Assert(CGAffineTransformIsIdentity(dock.transform),@"69 light restore after idle");[defaults removeObjectForKey:@"tt.reference69.scrollMode"];FixtureLog(@"PASS Reference69 scroll idle restore");fflush(stdout);exit(0);});return;
    }
    [(UIControl *)tabs[4] setSelected:NO];[defaults removeObjectForKey:@"tt.reference69.scrollMode"];apply(window);[scroll removeFromSuperview];
    Assert(CGAffineTransformIsIdentity(dock.transform)&&circle.hidden,@"69 restoring default clears all scroll effects");
}
@interface R69App:UIResponder<UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@property(nonatomic,strong) NSMutableDictionary *hits;
@property(nonatomic,strong) UILabel *status;
@end
@implementation R69App
- (void)hit:(id)sender{UIView *c=[sender isKindOfClass:UIGestureRecognizer.class]?((UIGestureRecognizer *)sender).view:sender;NSString *key=c.accessibilityIdentifier;self.hits[key]=@([self.hits[key] integerValue]+1);self.status.text=[NSString stringWithFormat:@"%@=%@",key,self.hits[key]];}
- (void)wire:(UIControl *)c key:(NSString *)key{c.accessibilityIdentifier=key;[c addTarget:self action:@selector(hit:) forControlEvents:UIControlEventTouchUpInside];}
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options{
    for(NSString *argument in NSProcessInfo.processInfo.arguments)if([argument hasPrefix:@"--settings-"])SettingsTest(argument);
    self.hits=[NSMutableDictionary new];self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    UIViewController *vc=[UIViewController new];vc.view.backgroundColor=[UIColor colorWithRed:24./255 green:28./255 blue:31./255 alpha:1];self.window.rootViewController=vc;[self.window makeKeyAndVisible];
    self.status=[[UILabel alloc] initWithFrame:CGRectMake(12,140,300,40)];self.status.accessibilityIdentifier=@"native-result";self.status.textColor=UIColor.whiteColor;[vc.view addSubview:self.status];
    CGFloat W=self.window.bounds.size.width,H=self.window.bounds.size.height;
    UILabel *watermark=[[UILabel alloc] initWithFrame:CGRectMake(18,H*.22,W-90,55)];watermark.text=@"SIMULATOR FIXTURE\nNative actions and test counts";watermark.numberOfLines=2;watermark.textColor=UIColor.lightGrayColor;watermark.font=[UIFont systemFontOfSize:13];[vc.view addSubview:watermark];
    UILabel *caption=[[UILabel alloc] initWithFrame:CGRectMake(18,H*.8,W-95,65)];caption.text=@"@sample_creator\nReference layout test scene\n♫ Original sound";caption.numberOfLines=3;caption.textColor=UIColor.whiteColor;caption.font=[UIFont systemFontOfSize:14];[vc.view addSubview:caption];
    TTKTabBar *bar=[[TTKTabBar alloc] initWithFrame:CGRectMake(0,H-90,W,90)];NSMutableArray *tabs=[NSMutableArray new];
    NSArray *keys=@[@"home",@"friends",@"create",@"inbox",@"profile"];
    for(NSUInteger i=0;i<5;i++){UIControl *b=i==2?[AWETabBarPlusButton new]:[TTKTabBarButton new];b.frame=CGRectMake(W*i/5,0,W/5,49);[self wire:b key:keys[i]];[bar addSubview:b];[tabs addObject:b];}[vc.view addSubview:bar];
    TTKSearchEntranceButton *search=[[TTKSearchEntranceButton alloc] initWithFrame:CGRectMake(W-48,65,40,40)];[self wire:search key:@"search"];[vc.view addSubview:search];
    TTKFeedRightInteractionStackView *rail=[[TTKFeedRightInteractionStackView alloc] initWithFrame:CGRectMake(W-65,H*.39,60,H*.49)];[vc.view addSubview:rail];
    NSArray *railNames=@[@"like",@"comment",@"save",@"share"],*counts=@[@"85.8K",@"161",@"1,631",@"9,228"];
    NSMutableArray *actions=[NSMutableArray new];
    for(NSUInteger i=0;i<4;i++){AWEFeedVideoButton *b=[[AWEFeedVideoButton alloc] initWithFrame:CGRectMake(0,i*65,58,64)];b.imageNameString=railNames[i];[self wire:b key:railNames[i]];UILabel *l=[[UILabel alloc] initWithFrame:CGRectMake(0,36,58,18)];l.text=counts[i];[b addSubview:l];UIImageView *glyph=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"heart.fill"]];glyph.frame=CGRectMake(12,0,32,32);[b addSubview:glyph];[rail addSubview:b];[actions addObject:b];}
    AWEPlayInteractionMusicView *music=[[AWEPlayInteractionMusicView alloc] initWithFrame:CGRectMake(0,270,42,42)];music.accessibilityIdentifier=@"music";UITapGestureRecognizer *musicTap=[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(hit:)];[music addGestureRecognizer:musicTap];
    UIGraphicsImageRenderer *art=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(40,40)];UIImage *thumb=[art imageWithActions:^(UIGraphicsImageRendererContext *ctx){[[UIColor colorWithRed:.65 green:.31 blue:.16 alpha:1] setFill];UIRectFill(CGRectMake(0,0,40,40));[[UIColor colorWithWhite:.9 alpha:1] setFill];UIRectFill(CGRectMake(14,8,12,24));}];[music addSubview:[[UIImageView alloc] initWithImage:thumb]];[rail addSubview:music];
    UIControl *comment=actions[1];[comment removeTarget:self action:@selector(hit:) forControlEvents:UIControlEventTouchUpInside];UITapGestureRecognizer *commentTap=[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(hit:)];[comment addGestureRecognizer:commentTap];
    UIControl *save=actions[2];[save removeTarget:self action:@selector(hit:) forControlEvents:UIControlEventTouchUpInside];[save addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(hit:)]];
    void (*apply)(UIWindow *)=dlsym(RTLD_DEFAULT,"TTReference69Apply");void (*restore)(UIWindow *)=dlsym(RTLD_DEFAULT,"TTReference69Restore");Assert(apply&&restore,@"69 production entry points exported");
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC),dispatch_get_main_queue(),^{
        apply(self.window);UIView *surface=Find(self.window,@"reference69.surface");Assert(surface!=nil,@"69 production renderer attached");
        if([NSProcessInfo.processInfo.arguments containsObject:@"--ui-gestures"]){
            [NSTimer scheduledTimerWithTimeInterval:.03 repeats:YES block:^(NSTimer *t){apply(self.window);[bar setNeedsLayout];[bar layoutIfNeeded];}];return;
        }
        ScrollTest(self.window,tabs,apply);
        if([NSProcessInfo.processInfo.arguments containsObject:@"--scroll-idle"])return;
        Assert(self.hits.count==0,@"69 circle expansion never activates native tab");
        Assert(bar.alpha==1&&rail.alpha==1,@"69 native interaction ancestors remain visible");
        NSArray *labels=@[@"Home",@"For You",@"Inbox",@"Search",@"Profile",@"Create",@"Reels header",@"Friends",@"Like",@"Repost in share sheet",@"Send"];
        for(NSString *name in labels){UIButton *button=(id)Find(surface,name);Assert(button!=nil&&button.enabled,[NSString stringWithFormat:@"69 available %@",name]);[button sendActionsForControlEvents:UIControlEventTouchUpInside];}
        Assert([self.hits[@"home"] integerValue]==3,@"69 both dock feed icons and header call native Home");
        for(NSString *key in @[@"friends",@"create",@"inbox",@"search",@"profile",@"like"])Assert([self.hits[key] integerValue]==1,[NSString stringWithFormat:@"69 native %@ action exactly once",key]);
        Assert([self.hits[@"share"] integerValue]==2,@"69 Repost and Send both call native share");
        // Physical hit testing must return the original gesture-capable source,
        // not a proxy that merely happens to support sendActions in this fixture.
        NSArray *physicalLabels=@[@"Home",@"For You",@"Comment",@"Repost in share sheet",@"Send",@"Music"];
        NSArray *physicalSources=@[tabs[0],tabs[0],comment,actions[3],actions[3],music];
        for(NSUInteger i=0;i<physicalLabels.count;i++){
            UIView *button=Find(surface,physicalLabels[i]);CGPoint point=[button convertPoint:CGPointMake(CGRectGetMidX(button.bounds),17) toView:self.window];
            UIView *hit=[self.window hitTest:point withEvent:nil];Assert(hit==physicalSources[i],[NSString stringWithFormat:@"69 physical hit returns original %@",physicalLabels[i]]);
        }
        UIGestureRecognizer *observer=nil;for(UIGestureRecognizer *g in comment.gestureRecognizers)if([NSStringFromClass(g.class) isEqual:@"RR69Observer"])observer=g;
        Assert(observer!=nil,@"69 passive touch observer exists");
        UITouch *finger1=[UITouch new],*finger2=[UITouch new];
        [observer touchesBegan:[NSSet setWithObject:finger1] withEvent:nil];
        [observer touchesBegan:[NSSet setWithObject:finger2] withEvent:nil];
        CGAffineTransform held=comment.transform;CGRect heldBounds=comment.bounds;CGPoint heldCenter=comment.center;
        apply(self.window);[bar setNeedsLayout];[bar layoutIfNeeded];
        Assert(CGAffineTransformEqualToTransform(held,comment.transform)&&CGRectEqualToRect(heldBounds,comment.bounds)&&CGPointEqualToPoint(heldCenter,comment.center),@"69 held source survives scan and native relayout");
        [observer touchesEnded:[NSSet setWithObject:finger1] withEvent:nil];
        UIView *commentProxy=Find(surface,@"Comment");CGPoint samePortal=[commentProxy convertPoint:CGPointMake(CGRectGetMidX(commentProxy.bounds),17) toView:self.window];
        Assert([self.window hitTest:samePortal withEvent:nil]==comment,@"69 second finger on same portal reaches native source");
        Assert([[observer valueForKey:@"observing"] boolValue],@"69 first finger ending keeps second tracked");
        apply(self.window);Assert(CGAffineTransformEqualToTransform(held,comment.transform),@"69 second finger keeps scan frozen");
        [observer touchesEnded:[NSSet setWithObject:finger2] withEvent:nil];
        Assert(![[observer valueForKey:@"observing"] boolValue],@"69 final finger releases tracking");
        [observer reset];
        // Shared Home/Reels source cannot move while a different portal is held.
        UIView *homeSource=tabs[0];UIView *homeProxy=Find(surface,@"Home");
        CGPoint hp=[homeProxy convertPoint:CGPointMake(20,20) toView:self.window];[self.window hitTest:hp withEvent:nil];
        UIGestureRecognizer *homeObserver=nil;for(UIGestureRecognizer *g in homeSource.gestureRecognizers)if([NSStringFromClass(g.class) isEqual:@"RR69Observer"])homeObserver=g;
        [homeObserver touchesBegan:[NSSet setWithObject:finger1] withEvent:nil];CGAffineTransform homeHeld=homeSource.transform;
        UIView *reelsProxy=Find(surface,@"For You");CGPoint rp=[reelsProxy convertPoint:CGPointMake(20,20) toView:self.window];
        Assert([self.window hitTest:rp withEvent:nil]!=homeSource&&CGAffineTransformEqualToTransform(homeHeld,homeSource.transform),@"69 aliased second finger cannot steal or relocate held source");
        [homeObserver touchesCancelled:[NSSet setWithObject:finger1] withEvent:nil];[homeObserver reset];
        Assert([comment.gestureRecognizers containsObject:commentTap]&&[music.gestureRecognizers containsObject:musicTap],@"69 original gesture recognizers remain attached");
        UIButton *more=(id)Find(surface,@"More");[more sendActionsForControlEvents:UIControlEventTouchUpInside];
        UIButton *saveRow=(id)Find(surface,@"Save");UIButton *moreRow=(id)Find(surface,@"More options");
        Assert(saveRow.enabled&&moreRow.enabled,@"69 native Save and More rows accessible");
        CGPoint savePoint=[saveRow convertPoint:CGPointMake(92,24) toView:self.window];Assert([self.window hitTest:savePoint withEvent:nil]==actions[2],@"69 Save row physically hits original Save");
        Assert(save.gestureRecognizers.count>=1,@"69 Save retains gesture-only native target");
        [moreRow sendActionsForControlEvents:UIControlEventTouchUpInside];Assert([self.hits[@"share"] integerValue]==3,@"69 More row uses native share fallback");
        [more sendActionsForControlEvents:UIControlEventTouchUpInside];
        [self.window layoutIfNeeded];Shot(self.window,@"69-reference-portrait");
        UIView *first=surface;apply(self.window);Assert(Find(self.window,@"reference69.surface")==first,@"69 repeated layout reuses surface");
        for(int i=0;i<20;i++)apply(self.window);Assert(Find(self.window,@"reference69.surface")==first,@"69 repeated lifecycle remains stable");
        restore(self.window);Assert(bar.alpha>.99&&rail.alpha>.99&&search.alpha>.99,@"69 restore releases all native paint");Assert(!Find(self.window,@"reference69.surface"),@"69 restore removes custom hit regions");Assert(comment.gestureRecognizers.count==1&&music.gestureRecognizers.count==1,@"69 restore releases only added passive observers");Assert(CGAffineTransformIsIdentity(comment.transform)&&CGAffineTransformIsIdentity(music.transform),@"69 restore releases native geometry");
        apply(self.window);Shot(self.window,@"69-reference-restored-reapplied");
        // Artwork disappearing on reuse must restore a real music glyph.
        UIImageView *nativeArt=(id)music.subviews.firstObject;nativeArt.image=nil;apply(self.window);UIButton *musicProxy=(id)Find(Find(self.window,@"reference69.surface"),@"Music");Assert(musicProxy.currentImage!=nil,@"69 music fallback restored after artwork disappears");
        FixtureLog(@"STAGE delayed Search remove native source");[search removeFromSuperview];apply(self.window);FixtureLog(@"STAGE delayed Search fallback dispatch");UIButton *searchProxy=(id)Find(Find(self.window,@"reference69.surface"),@"Search");[searchProxy sendActionsForControlEvents:UIControlEventTouchUpInside];
        // Real disable changes the desired style before releasing the renderer.
        // A bare restore while style 1 remains enabled is intentionally reapplied
        // by the production lifecycle timer, unrelated to the Search callback.
        FixtureLog(@"STAGE delayed Search disabling style");[NSUserDefaults.standardUserDefaults setInteger:0 forKey:@"tt.interface.style"];
        NSUInteger searchesBeforeDisable=[self.hits[@"search"] unsignedIntegerValue];restore(self.window);FixtureLog(@"STAGE delayed Search renderer restored, waiting for stale callback");
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.6*NSEC_PER_SEC)),dispatch_get_main_queue(),^{Assert(!Find(self.window,@"reference69.surface"),@"69 delayed Search cannot recreate restored overlay");Assert([self.hits[@"search"] unsignedIntegerValue]==searchesBeforeDisable,@"69 delayed Search cannot invoke native action after disable");FixtureLog(@"PASS Reference69 production layout, native routing, reuse and restoration");fflush(stdout);exit(0);});
    });return YES;
}
@end
int main(int argc,char **argv){@autoreleasepool{
    setbuf(stdout,NULL);setbuf(stderr,NULL);signal(SIGSEGV,CrashTrace);signal(SIGBUS,CrashTrace);signal(SIGABRT,CrashTrace);
    [NSUserDefaults.standardUserDefaults setInteger:1 forKey:@"tt.interface.style"];
    NSString *path=[NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"LaunchTweak.dylib"];if(!dlopen(path.fileSystemRepresentation,RTLD_NOW|RTLD_GLOBAL)){fprintf(stderr,"FAIL dlopen %s\n",dlerror());return 1;}
    return UIApplicationMain(argc,argv,nil,NSStringFromClass(R69App.class));
}}
