#import <UIKit/UIGestureRecognizerSubclass.h>
// Reference layout, native destinations and native share actions only.
// No network, private selectors, gesture target inspection or invented counts.
typedef NS_ENUM(NSInteger, RR69ScrollMode) { RR69ScrollNone=0, RR69ScrollLight=1, RR69ScrollCircle=2 };
static NSString *const RR69ScrollModeKey=@"tt.reference69.scrollMode";
static RR69ScrollMode RR69Mode(void){
    id value=[NSUserDefaults.standardUserDefaults objectForKey:RR69ScrollModeKey];
    if(![value isKindOfClass:NSNumber.class]||CFGetTypeID((__bridge CFTypeRef)value)==CFBooleanGetTypeID())return RR69ScrollNone;
    double number=[value doubleValue];
    return number==1?RR69ScrollLight:(number==2?RR69ScrollCircle:RR69ScrollNone);
}
@class RR69State;
static void TTReference69Expand(RR69State *s);

@interface RR69Surface:UIView
@property(nonatomic,weak) RR69State *owner;
@end
static UIView *RR69Hit(RR69Surface *surface,UIView *candidate,CGPoint p,UIEvent *event);
@implementation RR69Surface
- (UIView *)hitTest:(CGPoint)p withEvent:(UIEvent *)e { UIView *v=[super hitTest:p withEvent:e];return RR69Hit(self,v,p,e); }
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
@property(nonatomic,strong) UILabel *countLabel;
@property(nonatomic,strong) UIView *dot;
@property(nonatomic) BOOL rail;
@property(nonatomic) BOOL nativeTouch;
@property(nonatomic,copy) void (^fallback)(void);
@end
@implementation RR69Button
- (instancetype)initWithFrame:(CGRect)f {
    if((self=[super initWithFrame:f])){
        self.tintColor=UIColor.whiteColor;self.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
        self.imageView.contentMode=UIViewContentModeScaleAspectFit;
        self.countLabel=[UILabel new];self.countLabel.font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];self.countLabel.textColor=UIColor.whiteColor;self.countLabel.textAlignment=NSTextAlignmentCenter;
        self.countLabel.userInteractionEnabled=NO;self.countLabel.adjustsFontSizeToFitWidth=YES;self.countLabel.minimumScaleFactor=.7;[self addSubview:self.countLabel];
        self.dot=[UIView new];self.dot.backgroundColor=[UIColor colorWithRed:1 green:.18 blue:.24 alpha:1];self.dot.layer.cornerRadius=3;self.dot.userInteractionEnabled=NO;self.dot.hidden=YES;[self addSubview:self.dot];
        [self addTarget:self action:@selector(activate) forControlEvents:UIControlEventTouchUpInside];
    }return self;
}
- (void)activate {if(self.showsMenuAsPrimaryAction&&self.menu)return;if(!RR69Invoke(self.native)&&self.fallback)self.fallback();}
- (CGRect)imageRectForContentRect:(CGRect)r {CGFloat s=self.rail?28:25;return CGRectMake((r.size.width-s)/2,self.rail?3:(r.size.height-s)/2,s,s);}
- (void)layoutSubviews {[super layoutSubviews];self.countLabel.frame=CGRectMake(0,34,self.bounds.size.width,17);self.dot.frame=CGRectMake(CGRectGetMidX(self.bounds)+9,CGRectGetMidY(self.bounds)-15,6,6);}
@end
@interface RR69State:NSObject
@property(nonatomic,strong) RR69Surface *surface;
@property(nonatomic,strong) UIView *dock,*selection,*menuPanel;
@property(nonatomic,strong) UIButton *expandButton;
@property(nonatomic) CGRect expandedFrame;
@property(nonatomic) NSUInteger activeTab;
@property(nonatomic) BOOL minimized;
@property(nonatomic) RR69ScrollMode scrollMode;
@property(nonatomic,strong) RR69Button *menuSave,*menuMore;
@property(nonatomic,strong) NSMutableArray<RR69Button *> *tabs,*actions,*top;
@property(nonatomic,strong) NSMapTable<UIView *,NSNumber *> *hidden;
@property(nonatomic,strong) NSMapTable<UIView *,NSDictionary *> *moves;
@property(nonatomic,strong) NSMapTable<UIView *,UIGestureRecognizer *> *observers;
@property(nonatomic) NSUInteger tracking;
@property(nonatomic) NSUInteger scrollGeneration;
@property(nonatomic) BOOL collapsed;
@property(nonatomic,copy) void (^afterTouch)(void);
@property(nonatomic,weak) UIView *menuSource,*saveSource;
@property(nonatomic,weak) UIView *bar,*rail,*search;
@property(nonatomic,strong) UIImageView *music;
@end
@implementation RR69State @end
@interface RR69Observer:UIGestureRecognizer<UIGestureRecognizerDelegate>
@property(nonatomic,weak) RR69State *owner;
@property(nonatomic) BOOL observing;
@property(nonatomic,strong) NSMutableSet *outstanding;
@end
@implementation RR69Observer
- (instancetype)init {if((self=[super initWithTarget:nil action:nil])){self.outstanding=[NSMutableSet new];self.delegate=self;self.cancelsTouchesInView=NO;self.delaysTouchesBegan=NO;self.delaysTouchesEnded=NO;}return self;}
- (BOOL)canPreventGestureRecognizer:(UIGestureRecognizer *)other{return NO;}
- (BOOL)canBePreventedByGestureRecognizer:(UIGestureRecognizer *)other{return NO;}
- (BOOL)gestureRecognizer:(UIGestureRecognizer *)g shouldRecognizeSimultaneouslyWithGestureRecognizer:(UIGestureRecognizer *)other{return YES;}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding unionSet:touches];if(!self.observing){self.owner.tracking++;self.observing=YES;self.state=UIGestureRecognizerStateBegan;}}
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {self.state=UIGestureRecognizerStateChanged;}
- (void)finish {if(self.observing&&self.owner.tracking)self.owner.tracking--;if(self.observing&&(self.view==self.owner.menuSave.native||self.view==self.owner.menuMore.native))self.owner.menuPanel.hidden=YES;self.observing=NO;[self.outstanding removeAllObjects];if(!self.owner.tracking){[self.owner.bar setNeedsLayout];void (^pending)(void)=self.owner.afterTouch;self.owner.afterTouch=nil;if(pending){__weak RR69State *weakOwner=self.owner;dispatch_async(dispatch_get_main_queue(),^{RR69State *owner=weakOwner;if(owner.tracking)owner.afterTouch=pending;else pending();});}}}
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding minusSet:touches];if(!self.outstanding.count){[self finish];self.state=UIGestureRecognizerStateEnded;}}
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding minusSet:touches];if(!self.outstanding.count){[self finish];self.state=UIGestureRecognizerStateCancelled;}}
- (void)reset {[self finish];[super reset];}
@end
static void RR69Move(RR69State *s,UIView *native,CGRect target,UIView *coordinates){
    if(!native.superview)return;
    RR69Observer *active=(id)[s.observers objectForKey:native];if(active.observing)return;
    if(![s.moves objectForKey:native])[s.moves setObject:@{@"tx":[NSValue valueWithCGAffineTransform:native.transform],@"bounds":[NSValue valueWithCGRect:native.bounds],@"center":[NSValue valueWithCGPoint:native.center],@"bg":native.backgroundColor?:(id)NSNull.null} forKey:native];
    NSDictionary *record=[s.moves objectForKey:native];native.transform=[record[@"tx"] CGAffineTransformValue];
    CGPoint center=[coordinates convertPoint:CGPointMake(CGRectGetMidX(target),CGRectGetMidY(target)) toView:native.superview];
    CGPoint old=native.center;CGRect local=[coordinates convertRect:target toView:native.superview];
    CGAffineTransform tx=CGAffineTransformMakeScale(local.size.width/MAX(1,native.bounds.size.width),local.size.height/MAX(1,native.bounds.size.height));tx.tx=center.x-old.x;tx.ty=center.y-old.y;native.transform=tx;native.backgroundColor=UIColor.clearColor;
    if(![s.observers objectForKey:native]){RR69Observer *observer=[RR69Observer new];observer.owner=s;[native addGestureRecognizer:observer];[s.observers setObject:observer forKey:native];}
}
static UIView *RR69Hit(RR69Surface *surface,UIView *candidate,CGPoint p,UIEvent *event){
    if(candidate==surface){
        // Old tab portals must not activate invisible native tabs behind the circle.
        if(surface.owner.minimized&&CGRectContainsPoint(surface.owner.expandedFrame,p))return surface;
        return nil;
    }
    UIView *v=candidate;while(v&&v!=surface&&![v isKindOfClass:RR69Button.class])v=v.superview;
    if([v isKindOfClass:RR69Button.class]){
        RR69Button *b=(id)v;
        if(b.nativeTouch&&b.native.window){
            RR69Observer *active=(id)[surface.owner.observers objectForKey:b.native];
            if(active.observing){CGPoint local=[surface convertPoint:p toView:b.native];if([b.native pointInside:local withEvent:event])return [b.native hitTest:local withEvent:event]?:b.native;return surface;}
            CGRect target=[b convertRect:b.bounds toView:surface];RR69Move(surface.owner,b.native,target,surface);
            UIView *hit=[b.native hitTest:[surface convertPoint:p toView:b.native] withEvent:event];
            if(hit)return hit;
        }
    }
    return candidate;
}
static BOOL RR69Tracking(UIWindow *w);
static const void *RR69Key=&RR69Key;
static BOOL RR69Tracking(UIWindow *w){return ((RR69State *)objc_getAssociatedObject(w,RR69Key)).tracking>0;}
static void RR69Release(RR69State *s) {
    for(UIView *v in s.moves.keyEnumerator.allObjects){NSDictionary *r=[s.moves objectForKey:v];v.transform=CGAffineTransformIdentity;v.bounds=[r[@"bounds"] CGRectValue];v.center=[r[@"center"] CGPointValue];v.transform=[r[@"tx"] CGAffineTransformValue];v.backgroundColor=r[@"bg"]==NSNull.null?nil:r[@"bg"];}
    [s.moves removeAllObjects];
    for(UIView *v in s.hidden.keyEnumerator.allObjects)v.alpha=[[s.hidden objectForKey:v] doubleValue];
    [s.hidden removeAllObjects];
}
static void RR69DockLayout(RR69State *s){
    if(s.tracking)return;
    s.dock.transform=CGAffineTransformIdentity;
    BOOL circle=s.scrollMode==RR69ScrollCircle&&s.minimized;
    CGRect full=s.expandedFrame;
    s.dock.frame=circle?CGRectMake(CGRectGetMaxX(full)-56,CGRectGetMaxY(full)-56,56,56):full;
    s.dock.layer.cornerRadius=circle?28:30;
    s.selection.hidden=circle;
    for(RR69Button *tab in s.tabs){tab.hidden=circle;tab.accessibilityElementsHidden=circle;}
    s.expandButton.hidden=!circle;s.expandButton.frame=s.dock.bounds;
    RR69Button *selected=s.tabs[MIN(s.activeTab,s.tabs.count-1)];
    [s.expandButton setImage:selected.currentImage forState:UIControlStateNormal];
    s.expandButton.accessibilityValue=selected.accessibilityLabel;
    s.dock.transform=!circle&&s.scrollMode==RR69ScrollLight&&s.collapsed?CGAffineTransformMakeScale(.84,.84):CGAffineTransformIdentity;
}
static void TTReference69Expand(RR69State *s){
    if(s.tracking){__weak RR69State *weak=s;s.afterTouch=^{TTReference69Expand(weak);};return;}
    s.minimized=NO;RR69DockLayout(s);[s.bar setNeedsLayout];
}
@interface RR69ExpandTarget:NSObject
@property(nonatomic,weak) RR69State *owner;
- (void)expand;
@end
@implementation RR69ExpandTarget
- (void)expand {TTReference69Expand(self.owner);}
@end
static void RR69Scroll(UIScrollView *scroll,CGPoint previous){
    RR69State *s=objc_getAssociatedObject(scroll.window,RR69Key);
    if(!s||s.tracking||!s.rail.window||(!scroll.dragging&&!scroll.decelerating))return;
    CGFloat dx=scroll.contentOffset.x-previous.x,dy=scroll.contentOffset.y-previous.y;
    if(fabs(dy)<.5||fabs(dy)<=fabs(dx)||scroll.contentSize.height<=scroll.bounds.size.height)return;
    // Only the outer vertical feed pager, never comments, carousels or nested lists.
    BOOL feed=NO;
    for(UIView *v=scroll;v;v=v.superview){
        NSString *name=NSStringFromClass(v.class).lowercaseString;
        if([name containsString:@"comment"]||[name containsString:@"reply"]||[name containsString:@"profile"]||[name containsString:@"horizontal"])return;
        if(v!=scroll&&[v isKindOfClass:UIScrollView.class])return;
        if([name containsString:@"feed"])feed=YES;
    }
    if(!feed)return;
    // Ignore bounce-back at either edge. UIKit increasing contentOffset.y is down.
    CGFloat bottom=MAX(-scroll.adjustedContentInset.top,scroll.contentSize.height-scroll.bounds.size.height+scroll.adjustedContentInset.bottom);
    if(scroll.contentOffset.y < -scroll.adjustedContentInset.top || scroll.contentOffset.y>bottom)return;
    RR69ScrollMode mode=RR69Mode();
    if(mode!=s.scrollMode){s.scrollMode=mode;s.minimized=NO;s.collapsed=NO;++s.scrollGeneration;}
    if(mode==RR69ScrollNone){RR69DockLayout(s);return;}
    if(mode==RR69ScrollCircle){s.minimized=dy>0;RR69DockLayout(s);return;}
    s.collapsed=YES;NSUInteger generation=++s.scrollGeneration;
    // Keep the expansion control hittable during an interrupted light-mode animation.
    [UIView animateWithDuration:.16 delay:0 options:UIViewAnimationOptionAllowUserInteraction|UIViewAnimationOptionBeginFromCurrentState animations:^{RR69DockLayout(s);} completion:nil];
    __weak RR69State *weak=s;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        RR69State *state=weak;if(!state||state.scrollGeneration!=generation)return;state.collapsed=NO;
        if(!state.tracking)[UIView animateWithDuration:.2 delay:0 options:UIViewAnimationOptionAllowUserInteraction|UIViewAnimationOptionBeginFromCurrentState animations:^{RR69DockLayout(state);} completion:nil];
    });
}
static void RR69Hide(RR69State *s,UIView *v){if(!v)return;if(![s.hidden objectForKey:v])[s.hidden setObject:@(v.alpha) forKey:v];v.alpha=0;}
static void RR69Paint(RR69State *s,UIView *v,NSUInteger depth){
    if(depth>8)return;
    if([v isKindOfClass:UIImageView.class]||[v isKindOfClass:UILabel.class]||[NSStringFromClass(v.class) isEqualToString:@"TTGActionGlyph"]){RR69Hide(s,v);return;}
    for(UIView *c in [v.subviews copy])RR69Paint(s,c,depth+1);
}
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
        if([@[@"AWEPlayInteractionMoreView",@"AWEFeedMoreButton",@"TTKFeedMoreButton"] containsObject:n])d[@"more"]=v;
        if([n isEqualToString:@"AWEFeedVideoButton"]){
            JKKind kind=JKKindOf(v);
            if(kind==JKKindLike)d[@"like"]=v;
            if(kind==JKKindComment)d[@"comment"]=v;
            if(kind==JKKindSave)d[@"save"]=v;
            if(kind==JKKindShare)d[@"share"]=v;
            NSString *imageName=JKObject(v,@"imageNameString");if([imageName isKindOfClass:NSString.class]&&([imageName.lowercaseString containsString:@"more"]||[imageName.lowercaseString containsString:@"ellipsis"]))d[@"more"]=v;
        }
    }
    for(UIView *c in [v.subviews copy])RR69Find(c,d,depth+1,budget);
}
static RR69Button *RR69Make(UIView *parent,NSString *symbol,NSString *label,BOOL rail){
    RR69Button *b=[RR69Button new];b.rail=rail;b.nativeTouch=YES;b.accessibilityLabel=label;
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
    b.countLabel.text=count?JKCountText(native,0):nil;
    b.accessibilityValue=b.countLabel.text;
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
    s.afterTouch=nil;RR69Release(s);for(UIView *source in s.observers.keyEnumerator.allObjects)[source removeGestureRecognizer:[s.observers objectForKey:source]];[s.observers removeAllObjects];[s.surface removeFromSuperview];objc_setAssociatedObject(w,RR69Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
__attribute__((visibility("default"))) void TTReference69Apply(UIWindow *w){
    if(!NSThread.isMainThread||!w||w.hidden||w.bounds.size.width<200)return;
    RR69State *s=objc_getAssociatedObject(w,RR69Key);if(s.tracking)return;RR69Release(s);
    NSMutableDictionary *d=[NSMutableDictionary new];NSUInteger budget=2500;RR69Find(w,d,0,&budget);
    UIView *bar=d[@"bar"];NSMutableArray *native=[NSMutableArray new];
    for(UIView *v in bar.subviews){NSString *n=NSStringFromClass(v.class);if([n isEqualToString:@"TTKTabBarButton"]||[n isEqualToString:@"AWETabBarPlusButton"])[native addObject:v];}
    [native sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){return [@(a.frame.origin.x) compare:@(b.frame.origin.x)];}];
    if(native.count!=5||![NSStringFromClass([native[2] class]) isEqualToString:@"AWETabBarPlusButton"]){TTReference69Restore(w);return;}
    UIView *host=w.rootViewController.view;
    if(!host||!bar.window){TTReference69Restore(w);return;}
    if(!s){
        s=[RR69State new];s.hidden=[NSMapTable weakToStrongObjectsMapTable];s.moves=[NSMapTable weakToStrongObjectsMapTable];s.observers=[NSMapTable weakToStrongObjectsMapTable];s.surface=[RR69Surface new];s.surface.owner=s;s.surface.accessibilityIdentifier=@"reference69.surface";s.surface.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
        s.dock=[UIView new];s.dock.backgroundColor=[UIColor colorWithWhite:.055 alpha:.96];s.dock.layer.cornerRadius=30;s.dock.accessibilityIdentifier=@"reference69.dock";[s.surface addSubview:s.dock];
        UIVisualEffectView *glass=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark]];glass.frame=s.dock.bounds;glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;glass.userInteractionEnabled=NO;[s.dock addSubview:glass];s.dock.clipsToBounds=YES;
        s.selection=[UIView new];s.selection.backgroundColor=[UIColor colorWithWhite:.25 alpha:1];s.selection.layer.cornerRadius=22;s.selection.userInteractionEnabled=NO;[s.dock addSubview:s.selection];
        s.expandButton=[UIButton new];s.expandButton.tintColor=UIColor.whiteColor;s.expandButton.accessibilityIdentifier=@"reference69.expand";s.expandButton.accessibilityLabel=@"Expand tab bar";
        RR69ExpandTarget *expandTarget=[RR69ExpandTarget new];expandTarget.owner=s;
        [s.expandButton addTarget:expandTarget action:@selector(expand) forControlEvents:UIControlEventTouchUpInside];
        objc_setAssociatedObject(s.expandButton,@selector(expand),expandTarget,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        RR69Observer *expandObserver=[RR69Observer new];expandObserver.owner=s;[s.expandButton addGestureRecognizer:expandObserver];[s.dock addSubview:s.expandButton];
        s.tabs=[NSMutableArray new];NSArray *icons=@[@"house",@"play.rectangle",@"paperplane",@"magnifyingglass",@"person.crop.circle"],*labels=@[@"Home",@"For You",@"Inbox",@"Search",@"Profile"];
        for(NSUInteger i=0;i<5;i++)[s.tabs addObject:RR69Make(s.dock,icons[i],labels[i],NO)];
        s.actions=[NSMutableArray new];icons=@[@"heart",@"bubble.right",@"arrow.2.squarepath",@"paperplane",@"line.2.horizontal",@"music.note"];
        labels=@[@"Like",@"Comment",@"Repost in share sheet",@"Send",@"More",@"Music"];
        for(NSUInteger i=0;i<6;i++)[s.actions addObject:RR69Make(s.surface,icons[i],labels[i],YES)];
        s.music=[UIImageView new];s.music.contentMode=UIViewContentModeScaleAspectFill;s.music.clipsToBounds=YES;s.music.layer.cornerRadius=5;s.music.userInteractionEnabled=NO;[s.actions[5] addSubview:s.music];
        s.top=[NSMutableArray new];[s.top addObject:RR69Make(s.surface,@"plus",@"Create",NO)];
        [s.top addObject:RR69Make(s.surface,@"",@"Reels header",NO)];[s.top addObject:RR69Make(s.surface,@"",@"Friends",NO)];
        [s.top[1] setTitle:@"For you ▾ |" forState:UIControlStateNormal];[s.top[2] setTitle:@"Friends" forState:UIControlStateNormal];
        s.top[1].titleLabel.font=[UIFont systemFontOfSize:22 weight:UIFontWeightBold];s.top[2].titleLabel.font=[UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
        objc_setAssociatedObject(w,RR69Key,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(s.surface.superview!=host)[host addSubview:s.surface];
    s.surface.frame=host.bounds;s.bar=bar;s.rail=d[@"rail"];if(d[@"search"])s.search=d[@"search"];
    // Do not cover pushed screens or a different tab's own content with feed actions.
    BOOL feed=s.rail!=nil;
    CGFloat W=host.bounds.size.width,H=host.bounds.size.height;
    CGFloat height=60;
    RR69ScrollMode mode=RR69Mode();if(mode!=s.scrollMode){s.scrollMode=mode;s.minimized=NO;s.collapsed=NO;++s.scrollGeneration;}
    s.dock.transform=CGAffineTransformIdentity;s.expandedFrame=CGRectMake(22,H-82,W-44,height);s.dock.frame=s.expandedFrame;CGFloat slot=s.dock.bounds.size.width/5;
    for(NSUInteger i=0;i<5;i++)s.tabs[i].frame=CGRectMake(slot*i,0,slot,height);
    RR69Bind(s.tabs[0],native[0],NO);RR69Bind(s.tabs[1],native[0],NO);RR69Bind(s.tabs[2],native[3],NO);RR69Bind(s.tabs[3],s.search.window?s.search:nil,NO);RR69Bind(s.tabs[4],native[4],NO);
    // Search may be absent on a non-feed tab. Keep the last attached native search control.
    __weak UIWindow *weakWindow=w;__weak UIView *home=native[0];__weak RR69State *generation=s;
    s.tabs[3].enabled=YES;s.tabs[3].fallback=^{
        if(!RR69Invoke(home))return;
        // Native search belongs to the feed header. Return there first when
        // another tab has unloaded it, then use that header's native action.
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.35*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            UIWindow *window=weakWindow;RR69State *state=objc_getAssociatedObject(window,RR69Key);if(!state||state!=generation||JKStyle()!=1||!TTGEnabled())return;if(state.tracking){state.afterTouch=^{RR69State *current=objc_getAssociatedObject(weakWindow,RR69Key);if(current==generation&&JKStyle()==1&&TTGEnabled()){RR69Release(current);NSMutableDictionary *retry=[NSMutableDictionary new];NSUInteger n=2500;RR69Find(weakWindow,retry,0,&n);RR69Invoke(retry[@"search"]);TTReference69Apply(weakWindow);}};return;}RR69Release(state);
            NSMutableDictionary *found=[NSMutableDictionary new];NSUInteger remaining=2500;RR69Find(window,found,0,&remaining);
            RR69Invoke(found[@"search"]);TTReference69Apply(window);
        });
    };
    NSUInteger active=1;
    if([native[3] isKindOfClass:UIControl.class]&&[(UIControl *)native[3] isSelected])active=2;
    if([native[4] isKindOfClass:UIControl.class]&&[(UIControl *)native[4] isSelected])active=4;
    UITabBar *fake=JK59FakeBar(bar);if(fake.items.count==4&&fake.selectedItem){NSUInteger idx=[fake.items indexOfObjectIdenticalTo:fake.selectedItem];if(idx==2)active=2;if(idx==3)active=4;}
    s.activeTab=active;
    CGFloat selectedHeight=height*.63;s.selection.layer.cornerRadius=selectedHeight/2;
    s.selection.frame=CGRectMake(slot*active-4,(height-selectedHeight)/2,slot+8,selectedHeight);
    s.tabs[2].dot.hidden=!RR69Badge(native[3],0);s.tabs[4].dot.hidden=!RR69Badge(native[4],0);
    UIView *share=d[@"share"];
    NSArray *bindings=@[d[@"like"]?:NSNull.null,d[@"comment"]?:NSNull.null,share?:NSNull.null,share?:NSNull.null,(d[@"more"]?:share)?:NSNull.null,d[@"music"]?:NSNull.null];
    CGFloat centers[]={454./932,526./932,598./932,670./932,742./932,795./932};
    for(NSUInteger i=0;i<6;i++){
        RR69Button *b=s.actions[i];UIView *v=bindings[i]==NSNull.null?nil:bindings[i];RR69Bind(b,v,i<4);
        b.hidden=!feed||!v;b.frame=CGRectMake(W-45,H*centers[i]-14,36,i<4?54:44);
    }
    BOOL liked=[d[@"like"] isKindOfClass:UIControl.class]&&[(UIControl *)d[@"like"] isSelected];
    [s.actions[0] setImage:[UIImage systemImageNamed:liked?@"heart.fill":@"heart" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:28 weight:UIImageSymbolWeightRegular]] forState:UIControlStateNormal];
    s.actions[0].tintColor=liked?[UIColor colorWithRed:1 green:.19 blue:.33 alpha:1]:UIColor.whiteColor;
    // UIKit menu rows route physical touches to the original native controls,
    // including gesture-only Save/More implementations. No private invocation.
    if(!s.menuPanel){
        s.menuPanel=[UIView new];s.menuPanel.backgroundColor=[UIColor colorWithWhite:.09 alpha:.98];s.menuPanel.layer.cornerRadius=14;s.menuPanel.layer.borderWidth=.5;s.menuPanel.layer.borderColor=[UIColor colorWithWhite:1 alpha:.2].CGColor;
        s.menuPanel.hidden=YES;[s.surface addSubview:s.menuPanel];
        s.menuSave=RR69Make(s.menuPanel,@"",@"Save",NO);[s.menuSave setTitle:@"Save" forState:UIControlStateNormal];
        s.menuMore=RR69Make(s.menuPanel,@"",@"More options",NO);[s.menuMore setTitle:@"More options" forState:UIControlStateNormal];
    }
    s.menuPanel.frame=CGRectMake(MAX(8,W-236),MAX(w.safeAreaInsets.top,CGRectGetMinY(s.actions[4].frame)-80),184,96);
    s.menuSave.frame=CGRectMake(0,0,184,48);s.menuMore.frame=CGRectMake(0,48,184,48);
    RR69Bind(s.menuSave,d[@"save"],NO);RR69Bind(s.menuMore,d[@"more"]?:share,NO);
    s.actions[4].native=nil;s.actions[4].nativeTouch=NO;s.actions[4].enabled=feed;
    __weak RR69State *menuState=s;
    s.actions[4].fallback=^{RR69State *state=menuState;state.menuPanel.hidden=!state.menuPanel.hidden;if(!state.menuPanel.hidden){
        UIView *save=state.menuSave.native;NSNumber *alpha=[state.hidden objectForKey:save];if(alpha){save.alpha=alpha.doubleValue;[state.hidden removeObjectForKey:save];}
        for(RR69Button *row in @[state.menuSave,state.menuMore])if(row.native){RR69Move(state,row.native,[row convertRect:row.bounds toView:state.surface],state.surface);RR69Paint(state,row.native,0);}
        [state.surface bringSubviewToFront:state.menuPanel];
    }};
    s.music.image=RR69MusicImage(d[@"music"],0);s.music.frame=CGRectMake(3,0,30,30);s.music.hidden=s.music.image==nil;
    [s.actions[5] setImage:s.music.image?nil:[UIImage systemImageNamed:@"music.note"] forState:UIControlStateNormal];
    CGFloat top=w.safeAreaInsets.top+8;
    s.top[0].frame=CGRectMake(12,top,44,44);s.top[1].frame=CGRectMake(W/2-102,top,130,44);s.top[2].frame=CGRectMake(W/2+30,top,90,44);
    RR69Bind(s.top[0],native[2],NO);RR69Bind(s.top[1],native[0],NO);RR69Bind(s.top[2],native[1],NO);
    for(RR69Button *b in s.top)b.hidden=!feed;
    // Keep original controls and their recognizers in their original ancestry.
    // The surface hit test returns the real native view at the touched slot.
    // A passive observer prevents a layout refresh during that touch sequence.
    for(UIView *v in bar.subviews)if(![native containsObject:v])RR69Hide(s,v);
    RR69Button *homeSlot=s.tabs[1];
    RR69Move(s,native[0],[homeSlot convertRect:homeSlot.bounds toView:s.surface],s.surface);
    for(RR69Button *b in s.tabs)if(b.native&&b!=s.tabs[0]&&b!=homeSlot)RR69Move(s,b.native,[b convertRect:b.bounds toView:s.surface],s.surface);
    for(RR69Button *b in s.top)if(feed&&b.native&&b!=s.top[1])RR69Move(s,b.native,[b convertRect:b.bounds toView:s.surface],s.surface);
    for(NSUInteger i=0;i<6;i++){RR69Button *b=s.actions[i];if(!b.hidden&&b.native&&i!=2&&i!=4)RR69Move(s,b.native,[b convertRect:b.bounds toView:s.surface],s.surface);}
    for(UIView *v in native)RR69Paint(s,v,0);
    for(NSUInteger i=0;i<6;i++)if(s.actions[i].native)RR69Paint(s,s.actions[i].native,0);
    RR69Paint(s,d[@"search"],0);
    // Avatar/follow are intentionally not restyled or removed. Their native
    // controls remain reachable through the passthrough surface.
    if(s.menuPanel.hidden)RR69Hide(s,d[@"save"]);else for(RR69Button *row in @[s.menuSave,s.menuMore])if(row.native){RR69Move(s,row.native,[row convertRect:row.bounds toView:s.surface],s.surface);RR69Paint(s,row.native,0);}
    if(!feed)s.menuPanel.hidden=YES;
    if(!feed)s.minimized=NO;
    RR69DockLayout(s);
    RR69Hide(s,d[@"title"]);
}
