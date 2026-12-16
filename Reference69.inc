// Reference layout, native destinations and native share actions only.
// No network, private selectors, gesture target inspection or invented counts.
@interface RR69Surface:UIView @end
@implementation RR69Surface
- (UIView *)hitTest:(CGPoint)p withEvent:(UIEvent *)e { UIView *v=[super hitTest:p withEvent:e];return v==self?nil:v; }
@end
static BOOL RR69Invoke(UIView *v) {
    if(!v || !v.window)return NO;
    if([v isKindOfClass:UIControl.class]) {
        UIControl *c=(id)v;if(!c.enabled)return NO;
        UIControlEvents events=c.allControlEvents;
        if(events&UIControlEventTouchUpInside){[c sendActionsForControlEvents:UIControlEventTouchUpInside];return YES;}
        if(events&UIControlEventTouchDown){[c sendActionsForControlEvents:UIControlEventTouchDown];return YES;}
        if(events&UIControlEventPrimaryActionTriggered){[c sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];return YES;}
    }
    return [v accessibilityActivate];
}
@interface RR69Button:UIButton
@property(nonatomic,weak) UIView *native;
@property(nonatomic,strong) UILabel *count;
@property(nonatomic,strong) UIView *dot;
@property(nonatomic) BOOL rail;
@property(nonatomic,copy) void (^fallback)(void);
@end
@implementation RR69Button
- (instancetype)initWithFrame:(CGRect)f {
    if((self=[super initWithFrame:f])){
        self.tintColor=UIColor.whiteColor;self.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
        self.imageView.contentMode=UIViewContentModeScaleAspectFit;
        self.count=[UILabel new];self.count.font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];self.count.textColor=UIColor.whiteColor;self.count.textAlignment=NSTextAlignmentCenter;
        self.count.userInteractionEnabled=NO;self.count.adjustsFontSizeToFitWidth=YES;self.count.minimumScaleFactor=.7;[self addSubview:self.count];
        self.dot=[UIView new];self.dot.backgroundColor=[UIColor colorWithRed:1 green:.18 blue:.24 alpha:1];self.dot.layer.cornerRadius=3;self.dot.userInteractionEnabled=NO;self.dot.hidden=YES;[self addSubview:self.dot];
        [self addTarget:self action:@selector(activate) forControlEvents:UIControlEventTouchUpInside];
    }return self;
}
- (void)activate {if(!RR69Invoke(self.native)&&self.fallback)self.fallback();}
- (CGRect)imageRectForContentRect:(CGRect)r {CGFloat s=self.rail?28:25;return CGRectMake((r.size.width-s)/2,self.rail?3:(r.size.height-s)/2,s,s);}
- (void)layoutSubviews {[super layoutSubviews];self.count.frame=CGRectMake(0,34,self.bounds.size.width,17);self.dot.frame=CGRectMake(CGRectGetMidX(self.bounds)+9,CGRectGetMidY(self.bounds)-15,6,6);}
@end
@interface RR69State:NSObject
@property(nonatomic,strong) RR69Surface *surface;
@property(nonatomic,strong) UIView *dock,*selection;
@property(nonatomic,strong) NSMutableArray<RR69Button *> *tabs,*actions,*top;
@property(nonatomic,strong) NSMapTable<UIView *,NSNumber *> *hidden;
@property(nonatomic,strong) NSMapTable<UIView *,NSNumber *> *paint;
@property(nonatomic,weak) UIView *bar,*rail,*search;
@property(nonatomic,strong) UIImageView *music;
@end
@implementation RR69State @end
static const void *RR69Key=&RR69Key;
static void RR69Release(RR69State *s) {
    for(UIView *v in s.hidden.keyEnumerator.allObjects)v.alpha=[[s.hidden objectForKey:v] doubleValue];
    [s.hidden removeAllObjects];
}
static void RR69Hide(RR69State *s,UIView *v){if(!v)return;if(![s.hidden objectForKey:v])[s.hidden setObject:@(v.alpha) forKey:v];v.alpha=0;}
static BOOL RR69Visible(UIView *v) {
    if(!v.window)return NO;
    for(UIView *a=v;a;a=a.superview)if(a.hidden||a.alpha<.01)return NO;
    return !CGRectIsEmpty(CGRectIntersection([v convertRect:v.bounds toView:v.window],v.window.bounds));
}
static void RR69Find(UIView *v,NSMutableDictionary *d,NSUInteger depth,NSUInteger *budget) {
    if(!*budget||depth>60||[v isKindOfClass:RR69Surface.class])return;--*budget;
    NSString *n=NSStringFromClass(v.class);
    if(RR69Visible(v)){
        if([n isEqualToString:@"TTKTabBar"])d[@"bar"]=v;
        if([n isEqualToString:@"TTKSearchEntranceButton"])d[@"search"]=v;
        if([n isEqualToString:@"TTKFeedRightInteractionStackView"])d[@"rail"]=v;
        if([n isEqualToString:@"TikTokFeedTabControl"])d[@"title"]=v;
        if([n isEqualToString:@"AWEPlayInteractionMusicView"])d[@"music"]=v;
        if([n isEqualToString:@"AWEFeedVideoButton"]){
            JKKind kind=JKKindOf(v);
            if(kind==JKKindLike)d[@"like"]=v;
            if(kind==JKKindComment)d[@"comment"]=v;
            if(kind==JKKindSave)d[@"save"]=v;
            if(kind==JKKindShare)d[@"share"]=v;
        }
    }
    for(UIView *c in [v.subviews copy])RR69Find(c,d,depth+1,budget);
}
static RR69Button *RR69Make(UIView *parent,NSString *symbol,NSString *label,BOOL rail){
    RR69Button *b=[RR69Button new];b.rail=rail;b.accessibilityLabel=label;
    UIImageSymbolConfiguration *cfg=[UIImageSymbolConfiguration configurationWithPointSize:rail?28:25 weight:UIImageSymbolWeightRegular];
    UIImage *image=symbol.length?[UIImage systemImageNamed:symbol withConfiguration:cfg]:nil;
    if([symbol isEqualToString:@"line.2.horizontal"]){
        UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(28,28)];
        image=[[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
            CGContextRef c=ctx.CGContext;CGContextSetStrokeColorWithColor(c,UIColor.whiteColor.CGColor);CGContextSetLineWidth(c,2);CGContextSetLineCap(c,kCGLineCapRound);
            CGContextMoveToPoint(c,4,10);CGContextAddLineToPoint(c,24,10);CGContextMoveToPoint(c,4,18);CGContextAddLineToPoint(c,24,18);CGContextStrokePath(c);
        }] imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    }
    [b setImage:image forState:UIControlStateNormal];[parent addSubview:b];return b;
}
static void RR69Bind(RR69Button *b,UIView *native,BOOL count){
    b.native=native;b.enabled=native!=nil;
    b.count.text=count?JKCountText(native,0):nil;
    b.accessibilityValue=b.count.text;
}
static BOOL RR69Badge(UIView *v,NSUInteger depth) {
    if(depth>5)return NO;
    if(!v.hidden&&v.alpha>.01&&[NSStringFromClass(v.class).lowercaseString containsString:@"unreaddot"])return YES;
    for(UIView *c in v.subviews)if(RR69Badge(c,depth+1))return YES;return NO;
}
static UIImage *RR69MusicImage(UIView *v,NSUInteger depth){
    if(depth>6)return nil;
    if([v isKindOfClass:UIImageView.class]&&((UIImageView *)v).image)return ((UIImageView *)v).image;
    for(UIView *c in v.subviews){UIImage *im=RR69MusicImage(c,depth+1);if(im)return im;}return nil;
}
__attribute__((visibility("default"))) void TTReference69Restore(UIWindow *w){
    RR69State *s=objc_getAssociatedObject(w,RR69Key);if(!s)return;
    RR69Release(s);[s.surface removeFromSuperview];objc_setAssociatedObject(w,RR69Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
__attribute__((visibility("default"))) void TTReference69Apply(UIWindow *w){
    if(!NSThread.isMainThread||!w||w.hidden||w.bounds.size.width<200)return;
    RR69State *s=objc_getAssociatedObject(w,RR69Key);RR69Release(s);
    NSMutableDictionary *d=[NSMutableDictionary new];NSUInteger budget=2500;RR69Find(w,d,0,&budget);
    UIView *bar=d[@"bar"];NSMutableArray *native=[NSMutableArray new];
    for(UIView *v in bar.subviews){NSString *n=NSStringFromClass(v.class);if([n isEqualToString:@"TTKTabBarButton"]||[n isEqualToString:@"AWETabBarPlusButton"])[native addObject:v];}
    [native sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){return [@(a.frame.origin.x) compare:@(b.frame.origin.x)];}];
    if(native.count!=5||![NSStringFromClass([native[2] class]) isEqualToString:@"AWETabBarPlusButton"]){TTReference69Restore(w);return;}
    UIView *host=w.rootViewController.view;
    if(!host||!bar.window){TTReference69Restore(w);return;}
    if(!s){
        s=[RR69State new];s.hidden=[NSMapTable weakToStrongObjectsMapTable];s.surface=[RR69Surface new];s.surface.accessibilityIdentifier=@"reference69.surface";s.surface.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
        s.dock=[UIView new];s.dock.backgroundColor=[UIColor colorWithWhite:.055 alpha:.96];s.dock.layer.cornerRadius=30;s.dock.accessibilityIdentifier=@"reference69.dock";[s.surface addSubview:s.dock];
        s.selection=[UIView new];s.selection.backgroundColor=[UIColor colorWithWhite:.25 alpha:1];s.selection.layer.cornerRadius=22;s.selection.userInteractionEnabled=NO;[s.dock addSubview:s.selection];
        s.tabs=[NSMutableArray new];NSArray *icons=@[@"house",@"play.rectangle",@"paperplane",@"magnifyingglass",@"person.crop.circle"],*labels=@[@"Home",@"For You",@"Inbox",@"Search",@"Profile"];
        for(NSUInteger i=0;i<5;i++)[s.tabs addObject:RR69Make(s.dock,icons[i],labels[i],NO)];
        s.actions=[NSMutableArray new];icons=@[@"heart",@"bubble.right",@"arrow.2.squarepath",@"paperplane",@"line.2.horizontal",@"music.note"];
        labels=@[@"Like",@"Comment",@"Repost in share sheet",@"Send",@"More",@"Music"];
        for(NSUInteger i=0;i<6;i++)[s.actions addObject:RR69Make(s.surface,icons[i],labels[i],YES)];
        s.music=[UIImageView new];s.music.contentMode=UIViewContentModeScaleAspectFill;s.music.clipsToBounds=YES;s.music.layer.cornerRadius=5;s.music.userInteractionEnabled=NO;[s.actions[5] addSubview:s.music];
        s.top=[NSMutableArray new];[s.top addObject:RR69Make(s.surface,@"plus",@"Create",NO)];
        [s.top addObject:RR69Make(s.surface,@"",@"Reels header",NO)];[s.top addObject:RR69Make(s.surface,@"",@"Friends",NO)];
        [s.top[1] setTitle:@"Reels" forState:UIControlStateNormal];[s.top[2] setTitle:@"Friends" forState:UIControlStateNormal];
        s.top[1].titleLabel.font=[UIFont systemFontOfSize:22 weight:UIFontWeightBold];s.top[2].titleLabel.font=[UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
        objc_setAssociatedObject(w,RR69Key,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(s.surface.superview!=host)[host addSubview:s.surface];
    s.surface.frame=host.bounds;s.bar=bar;s.rail=d[@"rail"];if(d[@"search"])s.search=d[@"search"];
    // Do not cover pushed screens or a different tab's own content with feed actions.
    BOOL feed=s.rail!=nil;
    CGFloat W=host.bounds.size.width,H=host.bounds.size.height;
    CGFloat bottom=MAX(8,H*.025),height=MIN(62,MAX(52,H*.062));
    s.dock.frame=CGRectMake(W*.075,H-bottom-height,W*.85,height);CGFloat slot=s.dock.bounds.size.width/5;
    for(NSUInteger i=0;i<5;i++)s.tabs[i].frame=CGRectMake(slot*i,0,slot,height);
    RR69Bind(s.tabs[0],native[0],NO);RR69Bind(s.tabs[1],native[0],NO);RR69Bind(s.tabs[2],native[3],NO);RR69Bind(s.tabs[3],s.search.window?s.search:nil,NO);RR69Bind(s.tabs[4],native[4],NO);
    // Search may be absent on a non-feed tab. Keep the last attached native search control.
    __weak UIWindow *weakWindow=w;__weak UIView *home=native[0];
    s.tabs[3].enabled=YES;s.tabs[3].fallback=^{
        if(!RR69Invoke(home))return;
        // Native search belongs to the feed header. Return there first when
        // another tab has unloaded it, then use that header's native action.
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.35*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            UIWindow *window=weakWindow;RR69State *state=objc_getAssociatedObject(window,RR69Key);RR69Release(state);
            NSMutableDictionary *found=[NSMutableDictionary new];NSUInteger remaining=2500;RR69Find(window,found,0,&remaining);
            RR69Invoke(found[@"search"]);TTReference69Apply(window);
        });
    };
    NSUInteger active=1;
    if([native[3] isKindOfClass:UIControl.class]&&[(UIControl *)native[3] isSelected])active=2;
    if([native[4] isKindOfClass:UIControl.class]&&[(UIControl *)native[4] isSelected])active=4;
    UITabBar *fake=JK59FakeBar(bar);if(fake.items.count==4&&fake.selectedItem){NSUInteger idx=[fake.items indexOfObjectIdenticalTo:fake.selectedItem];if(idx==2)active=2;if(idx==3)active=4;}
    CGFloat selectedHeight=height*.63;s.selection.layer.cornerRadius=selectedHeight/2;
    s.selection.frame=CGRectMake(slot*active-4,(height-selectedHeight)/2,slot+8,selectedHeight);
    s.tabs[2].dot.hidden=!RR69Badge(native[3],0);s.tabs[4].dot.hidden=!RR69Badge(native[4],0);
    UIView *share=d[@"share"];
    NSArray *bindings=@[d[@"like"]?:NSNull.null,d[@"comment"]?:NSNull.null,share?:NSNull.null,share?:NSNull.null,share?:NSNull.null,d[@"music"]?:NSNull.null];
    CGFloat centers[]={.493,.570,.652,.730,.806,.855};
    for(NSUInteger i=0;i<6;i++){
        RR69Button *b=s.actions[i];UIView *v=bindings[i]==NSNull.null?nil:bindings[i];RR69Bind(b,v,i<4);
        b.hidden=!feed||!v;b.frame=CGRectMake(W-55,H*centers[i]-14,48,i<4?54:44);
    }
    BOOL liked=[d[@"like"] isKindOfClass:UIControl.class]&&[(UIControl *)d[@"like"] isSelected];
    [s.actions[0] setImage:[UIImage systemImageNamed:liked?@"heart.fill":@"heart" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:28 weight:UIImageSymbolWeightRegular]] forState:UIControlStateNormal];
    s.actions[0].tintColor=liked?[UIColor colorWithRed:1 green:.19 blue:.33 alpha:1]:UIColor.whiteColor;
    // The visible native menu provides Save without adding a false repost API.
    __weak UIView *save=d[@"save"],*more=share;
    UIAction *saveAction=[UIAction actionWithTitle:@"Save" image:[UIImage systemImageNamed:@"bookmark"] identifier:nil handler:^(__unused UIAction *a){RR69Invoke(save);}];saveAction.attributes=save?0:UIMenuElementAttributesDisabled;
    UIAction *moreAction=[UIAction actionWithTitle:@"More options" image:[UIImage systemImageNamed:@"ellipsis"] identifier:nil handler:^(__unused UIAction *a){RR69Invoke(more);}];
    s.actions[4].menu=[UIMenu menuWithTitle:@"" children:@[saveAction,moreAction]];s.actions[4].showsMenuAsPrimaryAction=YES;
    s.music.image=RR69MusicImage(d[@"music"],0);s.music.frame=CGRectMake(9,0,30,30);s.music.hidden=s.music.image==nil;
    if(s.music.image)[s.actions[5] setImage:nil forState:UIControlStateNormal];
    CGFloat top=w.safeAreaInsets.top+8;
    s.top[0].frame=CGRectMake(12,top,44,44);s.top[1].frame=CGRectMake(W/2-85,top,84,44);s.top[2].frame=CGRectMake(W/2+5,top,90,44);
    RR69Bind(s.top[0],native[2],NO);RR69Bind(s.top[1],native[0],NO);RR69Bind(s.top[2],native[1],NO);
    for(RR69Button *b in s.top)b.hidden=!feed;
    RR69Hide(s,bar);RR69Hide(s,d[@"rail"]);RR69Hide(s,d[@"title"]);if(feed)RR69Hide(s,d[@"search"]);
}
