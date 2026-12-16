#import <UIKit/UIKit.h>
#import <dlfcn.h>
#import <UIKit/UIGestureRecognizerSubclass.h>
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
static void Assert(BOOL ok,NSString *message){if(!ok){NSLog(@"FAIL %@",message);exit(1);}NSLog(@"PASS %@",message);}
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
    if(fresh)[defaults removeObjectForKey:@"tt.reference69.enabled"];
    TikDogSettingsViewController *controller=[TikDogSettingsViewController new];
    [controller loadViewIfNeeded];
    UIView *original=[[UIView alloc] initWithFrame:CGRectMake(0,0,390,37)];
    UITableView *table=controller.tableView;table.tableHeaderView=original;
    id dataSource=table.dataSource,delegate=table.delegate;
    [controller viewWillAppear:NO];
    UIView *header=table.tableHeaderView;
    UISwitch *toggle=(id)Find(header,@"reference69.enabled");
    Assert([toggle isKindOfClass:UISwitch.class],@"69 native TikDog hook attaches real settings switch");
    Assert(controller.originalAppearances==1&&original.superview==header,@"69 native original settings method and header preserved");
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
    [defaults synchronize];
    NSLog(@"PASS Reference69 TikDog settings %@",mode);fflush(stdout);exit(0);
}
static void Shot(UIWindow *w,NSString *name){
    NSString *dir=[NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject stringByAppendingPathComponent:@"shots"];
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:w.bounds.size];
    UIImage *image=[r imageWithActions:^(__unused UIGraphicsImageRendererContext *ctx){[w drawViewHierarchyInRect:w.bounds afterScreenUpdates:YES];}];
    [UIImagePNGRepresentation(image) writeToFile:[dir stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"png"]] atomically:YES];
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
        [search removeFromSuperview];apply(self.window);UIButton *searchProxy=(id)Find(Find(self.window,@"reference69.surface"),@"Search");[searchProxy sendActionsForControlEvents:UIControlEventTouchUpInside];restore(self.window);
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.6*NSEC_PER_SEC)),dispatch_get_main_queue(),^{Assert(!Find(self.window,@"reference69.surface"),@"69 delayed Search cannot recreate restored overlay");NSLog(@"PASS Reference69 production layout, native routing, reuse and restoration");fflush(stdout);exit(0);});
    });return YES;
}
@end
int main(int argc,char **argv){@autoreleasepool{
    [NSUserDefaults.standardUserDefaults setInteger:1 forKey:@"tt.interface.style"];
    NSString *path=[NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"LaunchTweak.dylib"];if(!dlopen(path.fileSystemRepresentation,RTLD_NOW|RTLD_GLOBAL)){fprintf(stderr,"FAIL dlopen %s\n",dlerror());return 1;}
    return UIApplicationMain(argc,argv,nil,NSStringFromClass(R69App.class));
}}
