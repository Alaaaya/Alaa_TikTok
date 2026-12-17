#import <UIKit/UIGestureRecognizerSubclass.h>
// 70 Reels v2: Instagram Reels bottom bar and right rail drawn by Joker over TikTok.
// - Physical left-to-right geometry: every view we create is forced LTR and placed
//   with CALayer bounds/position. External setFrame:/setCenter: calls (TikTok's RTL
//   frame-mirroring swizzles) are ignored on our own classes.
// - Native destinations are found by identity, never by x position.
// - Native bar, rails, music discs, header and search entrance are masked (layer.mask),
//   so TikTok alpha animations cannot reveal them, but they stay alive and are
//   invoked from our buttons (target/action, or a physical touch portal for
//   gesture-only controls).
// No network, no private selectors, no invented counts. One guarded runtime read: the
// Menu button reads TikTok's own long-press recognizer target/action (_targets ivar)
// so the ORIGINAL long-press options panel opens; without it the button is hidden.
typedef NS_ENUM(NSInteger, RR69ScrollMode) { RR69ScrollNone=0, RR69ScrollLight=1, RR69ScrollCircle=2, RR69ScrollHide=3, RR69ScrollFade=4 };
typedef NS_ENUM(NSInteger, RR69BarBackground) { RR69BackgroundGlass=0, RR69BackgroundSolid=1 };
typedef NS_ENUM(NSInteger, RR69Tab) { RR69TabHome=0, RR69TabFriends=1, RR69TabCreate=2, RR69TabInbox=3, RR69TabProfile=4 };
static NSString *const RR69ScrollModeKey=@"tt.reference69.scrollMode";
static NSString *const RR69BackgroundKey=@"tt.reference69.barBackground";
static const NSInteger RR69ScrollModeCount=5;
// Strict preference parsing: only an integral NSNumber in range, never a BOOL or string.
static NSInteger RR69StrictInteger(NSString *key,NSInteger count){
    id value=[NSUserDefaults.standardUserDefaults objectForKey:key];
    if(![value isKindOfClass:NSNumber.class]||CFGetTypeID((__bridge CFTypeRef)value)==CFBooleanGetTypeID())return 0;
    double number=[value doubleValue];
    if(number!=floor(number)||number<0||number>=count)return 0;
    return (NSInteger)number;
}
static RR69ScrollMode RR69Mode(void){return (RR69ScrollMode)RR69StrictInteger(RR69ScrollModeKey,RR69ScrollModeCount);}
static RR69BarBackground RR69Background(void){return (RR69BarBackground)RR69StrictInteger(RR69BackgroundKey,2);}
static BOOL RR69Arabic(void){NSString *l=NSLocale.preferredLanguages.firstObject.lowercaseString;return [l hasPrefix:@"ar"];}
static NSString *RR69Text(NSString *en,NSString *ar){return RR69Arabic()?ar:en;}
static NSArray<NSString *> *RR69ScrollTitles(void){
    return RR69Arabic()?@[@"افتراضي",@"تصغير خفيف",@"زر واحد",@"إخفاء",@"شفاف"]:@[@"Default",@"Slight shrink",@"Single button",@"Hide",@"Transparent"];
}
static NSArray<NSString *> *RR69BackgroundTitles(void){
    return RR69Arabic()?@[@"زجاج",@"لون ثابت"]:@[@"Glass",@"Solid"];
}
// Legacy 1.7 "video under bar" helpers must not unclip or stretch narrow views while
// the Reels layout owns the screen (they leaked a clipped preview as a floating video).
static BOOL RR69LegacyStretchAllowed(void){return !(JKStyle()==1&&TTGEnabled());}
static BOOL RR69WideEnough(CGRect frame){return frame.size.width>=UIScreen.mainScreen.bounds.size.width*.95;}

#pragma mark - Physical LTR views
static NSInteger RR69Placing=0;
#define RR69_PHYSICAL_LTR \
- (UISemanticContentAttribute)semanticContentAttribute{return UISemanticContentAttributeForceLeftToRight;} \
- (void)setSemanticContentAttribute:(UISemanticContentAttribute)v{[super setSemanticContentAttribute:UISemanticContentAttributeForceLeftToRight];} \
- (UIUserInterfaceLayoutDirection)effectiveUserInterfaceLayoutDirection{return UIUserInterfaceLayoutDirectionLeftToRight;} \
- (void)setFrame:(CGRect)f{if(RR69Placing>0||CGRectIsEmpty(self.bounds))[super setFrame:f];} \
- (void)setCenter:(CGPoint)c{if(RR69Placing>0)[super setCenter:c];}
static void RR69Place(UIView *v,CGRect r){
    if(!v||!isfinite(r.origin.x)||!isfinite(r.origin.y)||!isfinite(r.size.width)||!isfinite(r.size.height))return;
    RR69Placing++;
    v.bounds=(CGRect){CGPointZero,r.size};
    CGPoint p=CGPointMake(r.origin.x+r.size.width*v.layer.anchorPoint.x,r.origin.y+r.size.height*v.layer.anchorPoint.y);
    v.center=p;v.layer.position=p;
    RR69Placing--;
}
static void RR69ForceLTR(UIView *v,NSUInteger depth){
    if(!v||depth>12)return;
    v.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
    if([v isKindOfClass:UIStackView.class])((UIStackView *)v).semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
    for(UIView *c in v.subviews)RR69ForceLTR(c,depth+1);
}
@interface RR69View:UIView @end
@implementation RR69View RR69_PHYSICAL_LTR @end
@interface RR69Label:UILabel @end
@implementation RR69Label RR69_PHYSICAL_LTR @end
@interface RR69ImageView:UIImageView @end
@implementation RR69ImageView RR69_PHYSICAL_LTR @end
@interface RR69EffectView:UIVisualEffectView @end
@implementation RR69EffectView RR69_PHYSICAL_LTR @end
@interface RR69GradientView:RR69View @end
@implementation RR69GradientView
+ (Class)layerClass{return CAGradientLayer.class;}
@end

// Real Liquid Glass when the runtime and SDK have it; UIBlurEffect otherwise.
static UIVisualEffect *RR69GlassEffect(BOOL interactive,BOOL clear){
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= __IPHONE_26_0
    if(@available(iOS 26.0,*)){
        UIGlassEffect *glass=[UIGlassEffect effectWithStyle:clear?UIGlassEffectStyleClear:UIGlassEffectStyleRegular];
        glass.interactive=interactive;
        if(!clear)glass.tintColor=[UIColor colorWithRed:24/255.0 green:28/255.0 blue:31/255.0 alpha:.62];
        return glass;
    }
#else
    Class cls=NSClassFromString(@"UIGlassEffect");
    if(cls&&[cls respondsToSelector:@selector(effectWithStyle:)]){
        id glass=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,@selector(effectWithStyle:),clear?1:0);
        if([glass respondsToSelector:@selector(setInteractive:)])((void(*)(id,SEL,BOOL))objc_msgSend)(glass,@selector(setInteractive:),interactive);
        if(!clear&&[glass respondsToSelector:@selector(setTintColor:)])((void(*)(id,SEL,id))objc_msgSend)(glass,@selector(setTintColor:),[UIColor colorWithRed:24/255.0 green:28/255.0 blue:31/255.0 alpha:.62]);
        if(glass)return glass;
    }
#endif
    return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark];
}
// Rail circles: a dark, subtle glass disc. The clear style lightened bright video behind
// the white glyphs (low contrast vs Instagram); a dark tint keeps them crisp.
static UIVisualEffect *RR69RailCircleEffect(void){
    UIColor *tint=[UIColor colorWithWhite:0 alpha:.34];
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= __IPHONE_26_0
    if(@available(iOS 26.0,*)){UIGlassEffect *g=[UIGlassEffect effectWithStyle:UIGlassEffectStyleRegular];g.interactive=NO;g.tintColor=tint;return g;}
#else
    Class cls=NSClassFromString(@"UIGlassEffect");
    if(cls&&[cls respondsToSelector:@selector(effectWithStyle:)]){
        id g=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,@selector(effectWithStyle:),0);
        if([g respondsToSelector:@selector(setTintColor:)])((void(*)(id,SEL,id))objc_msgSend)(g,@selector(setTintColor:),tint);
        if(g)return g;
    }
#endif
    return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark];
}
static BOOL RR69HasLiquidGlass(void){
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= __IPHONE_26_0
    if(@available(iOS 26.0,*))return YES;
#endif
    return NSClassFromString(@"UIGlassEffect")!=nil;
}
static UIColor *RR69Solid(void){return [UIColor colorWithRed:24/255.0 green:28/255.0 blue:31/255.0 alpha:1];} // #181C1F

#pragma mark - Icons
// Icons are baked solid white (AlwaysOriginal), so no tint adjustment, vibrancy or
// dimming can grey them, like Instagram's crisp white glyphs.
static UIImage *RR69SymbolColor(NSString *name,CGFloat size,UIImageSymbolWeight weight,UIColor *color){
    UIImageSymbolConfiguration *cfg=[UIImageSymbolConfiguration configurationWithPointSize:size weight:weight];
    UIImage *im=[UIImage systemImageNamed:name withConfiguration:cfg];
    return [im imageWithTintColor:color?:UIColor.whiteColor renderingMode:UIImageRenderingModeAlwaysOriginal];
}
static UIImage *RR69Symbol(NSString *name,CGFloat size,UIImageSymbolWeight weight){return RR69SymbolColor(name,size,weight,UIColor.whiteColor);}
// Instagram's "more" glyph: two rounded lines, the lower one shorter.
static UIImage *RR69MenuGlyph(CGFloat size){
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(size,size)];
    return [[r imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;CGContextSetStrokeColorWithColor(c,UIColor.whiteColor.CGColor);CGContextSetLineWidth(c,size*.1);CGContextSetLineCap(c,kCGLineCapRound);
        CGContextMoveToPoint(c,size*.14,size*.36);CGContextAddLineToPoint(c,size*.86,size*.36);
        CGContextMoveToPoint(c,size*.14,size*.64);CGContextAddLineToPoint(c,size*.62,size*.64);CGContextStrokePath(c);
    }] imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
}
static NSArray<NSString *> *RR69TabSymbols(BOOL selected){
    return selected?@[@"house.fill",@"person.2.fill",@"plus.app.fill",@"paperplane.fill",@"person.crop.circle.fill"]:@[@"house",@"person.2",@"plus.app",@"paperplane",@"person.crop.circle"];
}
static NSArray<NSString *> *RR69TabTitles(void){
    return RR69Arabic()?@[@"الرئيسية",@"الأصدقاء",@"إنشاء",@"البريد الوارد",@"الملف الشخصي"]:@[@"Home",@"Friends",@"Create",@"Inbox",@"Profile"];
}

#pragma mark - Buttons
@class RR69State;
@interface RR69Button:UIControl
@property(nonatomic,weak) UIView *native;
@property(nonatomic,weak) RR69State *owner;
@property(nonatomic,strong) RR69ImageView *icon;
@property(nonatomic,strong) RR69Label *countLabel;
@property(nonatomic,strong) RR69View *dot;
@property(nonatomic,strong) RR69EffectView *glass;
@property(nonatomic) BOOL rail,nativeTouch,portal;
@property(nonatomic) CGFloat iconSize;
@property(nonatomic,copy) NSString *identifier;
@property(nonatomic,copy) void (^onTap)(void);
@property(nonatomic,copy) void (^fallback)(void);
@end
static BOOL RR69Invoke(UIView *v);
static void RR69Haptic(void){
    static UIImpactFeedbackGenerator *g;if(!g)g=[[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
    [g impactOccurred];[g prepare];
}
@implementation RR69Button
RR69_PHYSICAL_LTR
- (instancetype)initWithFrame:(CGRect)f {
    if((self=[super initWithFrame:f])){
        self.tintColor=UIColor.whiteColor;self.clipsToBounds=NO;self.exclusiveTouch=YES;
        self.icon=[RR69ImageView new];self.icon.contentMode=UIViewContentModeScaleAspectFit;self.icon.userInteractionEnabled=NO;self.icon.tintColor=UIColor.whiteColor;
        self.icon.layer.shadowColor=UIColor.blackColor.CGColor;self.icon.layer.shadowOpacity=.38;self.icon.layer.shadowRadius=2.5;self.icon.layer.shadowOffset=CGSizeMake(0,.5);
        [self addSubview:self.icon];
        self.countLabel=[RR69Label new];self.countLabel.textColor=UIColor.whiteColor;self.countLabel.textAlignment=NSTextAlignmentCenter;
        self.countLabel.userInteractionEnabled=NO;self.countLabel.adjustsFontSizeToFitWidth=YES;self.countLabel.minimumScaleFactor=.7;
        self.countLabel.layer.shadowColor=UIColor.blackColor.CGColor;self.countLabel.layer.shadowOpacity=.5;self.countLabel.layer.shadowRadius=2;self.countLabel.layer.shadowOffset=CGSizeMake(0,.5);
        [self addSubview:self.countLabel];
        self.dot=[RR69View new];self.dot.backgroundColor=[UIColor colorWithRed:1 green:.19 blue:.25 alpha:1];self.dot.userInteractionEnabled=NO;self.dot.hidden=YES;[self addSubview:self.dot];
        [self addTarget:self action:@selector(touchDown) forControlEvents:UIControlEventTouchDown];
        [self addTarget:self action:@selector(touchUp) forControlEvents:UIControlEventTouchUpOutside|UIControlEventTouchCancel];
        [self addTarget:self action:@selector(activate) forControlEvents:UIControlEventTouchUpInside];
    }return self;
}
- (void)touchDown{[UIView animateWithDuration:.12 animations:^{self.icon.transform=CGAffineTransformMakeScale(.88,.88);}];}
- (void)touchUp{[UIView animateWithDuration:.35 delay:0 usingSpringWithDamping:.6 initialSpringVelocity:0 options:UIViewAnimationOptionAllowUserInteraction animations:^{self.icon.transform=CGAffineTransformIdentity;} completion:nil];}
- (void)activate {
    [self touchUp];RR69Haptic();
    if(self.onTap)self.onTap();
    if(!RR69Invoke(self.native)&&self.fallback)self.fallback();
}
- (void)setIconImage:(UIImage *)image{self.icon.image=image;}
// Explicit physical layout. Rail: icon on top, count below. Bar: icon centered.
- (void)layoutSubviews {
    [super layoutSubviews];
    CGSize b=self.bounds.size;CGFloat s=self.iconSize>0?self.iconSize:26;
    if(self.rail){
        RR69Place(self.icon,CGRectMake((b.width-s)/2,0,s,s));
        RR69Place(self.countLabel,CGRectMake((b.width-64)/2,s+4,64,16));
        if(self.glass)RR69Place(self.glass,CGRectMake((b.width-(s+12))/2,-6,s+12,s+12));
    } else {
        RR69Place(self.icon,CGRectMake((b.width-s)/2,(b.height-s)/2,s,s));
        RR69Place(self.countLabel,CGRectZero);
    }
    RR69Place(self.dot,CGRectMake(b.width/2+s*.32,b.height/2+s*.30,6,6));self.dot.layer.cornerRadius=3;
}
@end

#pragma mark - State
@interface RR69Surface:RR69View
@property(nonatomic,weak) RR69State *owner;
@end
@class RR69FeedObserver;
// Same persisted setting consumed by playerWillLoopPlaying: in Tweak.x. That
// existing hook calls TikTok's scrollToNextVideo, not a timer or synthetic swipe.
@interface RR69AutoSwitch:UISwitch
@end
@implementation RR69AutoSwitch
RR69_PHYSICAL_LTR
- (void)changed:(UISwitch *)sender {
    [NSUserDefaults.standardUserDefaults setBool:sender.on forKey:@"tt.extra.autoScroll"];
    self.accessibilityValue=sender.on?RR69Text(@"On",@"مفعّل"):RR69Text(@"Off",@"متوقف");
}
@end
@interface RR69State:NSObject
@property(nonatomic,strong) RR69Surface *surface;
@property(nonatomic,strong) RR69FeedObserver *feedObserver;
@property(nonatomic,weak) UIScrollView *trackedPager;
@property(nonatomic,strong) RR69View *dock,*rail,*selection,*solid;
@property(nonatomic,strong) RR69EffectView *glass;
@property(nonatomic,strong) RR69GradientView *gradient;
@property(nonatomic,strong) RR69Button *circleButton;
@property(nonatomic,strong) NSMutableArray<RR69Button *> *tabs,*actions,*top;
@property(nonatomic,strong) RR69ImageView *music;
@property(nonatomic,strong) RR69View *autoPanel;
@property(nonatomic,strong) RR69AutoSwitch *autoSwitch;
@property(nonatomic,strong) RR69Label *autoLabel;
@property(nonatomic,strong) RR69Button *creator;
@property(nonatomic,strong) NSMapTable<UIView *,id> *masks;
@property(nonatomic,strong) NSMapTable<UIView *,NSDictionary *> *moves,*narrowed;
@property(nonatomic,strong) NSMapTable<UIView *,UIGestureRecognizer *> *observers;
@property(nonatomic) CGRect fullDock,swallowBar,swallowRail;
@property(nonatomic) NSUInteger activeTab,tracking,scrollGeneration;
@property(nonatomic) BOOL collapsed,feed,backgroundApplied;
@property(nonatomic) RR69ScrollMode scrollMode;
@property(nonatomic) RR69BarBackground background;
@property(nonatomic) CGFloat unit;
@property(nonatomic) CFTimeInterval lastHomeTap;
@property(nonatomic,copy) NSString *mappingMethod,*menuPath,*menuAction;
@property(nonatomic,weak) UILongPressGestureRecognizer *menuPress;
@property(nonatomic,copy) void (^afterTouch)(void);
@property(nonatomic,weak) UIView *bar,*fakeBar,*search,*header;
@end
@implementation RR69State @end

#pragma mark - Touch portal for gesture-only native controls
@interface RR69Observer:UIGestureRecognizer<UIGestureRecognizerDelegate>
@property(nonatomic,weak) RR69State *owner;
@property(nonatomic,weak) RR69Button *button;
@property(nonatomic) BOOL observing;
@property(nonatomic,strong) NSMutableSet *outstanding;
@end
static void RR69Layout(RR69State *s,BOOL animated);
@implementation RR69Observer
- (instancetype)init {if((self=[super initWithTarget:nil action:nil])){self.outstanding=[NSMutableSet new];self.delegate=self;self.cancelsTouchesInView=NO;self.delaysTouchesBegan=NO;self.delaysTouchesEnded=NO;}return self;}
- (BOOL)canPreventGestureRecognizer:(UIGestureRecognizer *)other{return NO;}
- (BOOL)canBePreventedByGestureRecognizer:(UIGestureRecognizer *)other{return NO;}
- (BOOL)gestureRecognizer:(UIGestureRecognizer *)g shouldRecognizeSimultaneouslyWithGestureRecognizer:(UIGestureRecognizer *)other{return YES;}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding unionSet:touches];if(!self.observing){self.owner.tracking++;self.observing=YES;self.state=UIGestureRecognizerStateBegan;[self.button touchDown];}}
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {self.state=UIGestureRecognizerStateChanged;}
- (void)finish:(BOOL)ended {
    if(self.observing&&self.owner.tracking)self.owner.tracking--;
    BOOL was=self.observing;self.observing=NO;[self.outstanding removeAllObjects];
    if(was){RR69Button *b=self.button;[b touchUp];if(ended&&b){RR69Haptic();if(b.onTap)b.onTap();}}
    if(!self.owner.tracking){void (^pending)(void)=self.owner.afterTouch;self.owner.afterTouch=nil;
        if(pending){__weak RR69State *weakOwner=self.owner;dispatch_async(dispatch_get_main_queue(),^{RR69State *o=weakOwner;if(o.tracking)o.afterTouch=pending;else pending();});}}
}
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding minusSet:touches];if(!self.outstanding.count){[self finish:YES];self.state=UIGestureRecognizerStateEnded;}}
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {[self.outstanding minusSet:touches];if(!self.outstanding.count){[self finish:NO];self.state=UIGestureRecognizerStateCancelled;}}
- (void)reset {if(self.observing)[self finish:NO];[super reset];}
@end
// Only target/action controls are invoked directly. Gesture-only natives get the real touch.
static BOOL RR69TakesActions(UIView *v){
    if(![v isKindOfClass:UIControl.class]||!((UIControl *)v).enabled)return NO;
    UIControl *c=(UIControl *)v;UIControlEvents events=c.allControlEvents;
    if(!(events&(UIControlEventTouchUpInside|UIControlEventPrimaryActionTriggered|UIControlEventTouchDown)))return NO;
    for(id target in c.allTargets){id t=[target isKindOfClass:NSNull.class]?nil:target;
        if([c actionsForTarget:t forControlEvent:UIControlEventTouchUpInside].count||[c actionsForTarget:t forControlEvent:UIControlEventPrimaryActionTriggered].count||[c actionsForTarget:t forControlEvent:UIControlEventTouchDown].count)return YES;}
    return NO;
}
static BOOL RR69Invoke(UIView *v){
    if(!v||!v.window)return NO;
    if(RR69TakesActions(v)){
        UIControl *c=(id)v;UIControlEvents events=c.allControlEvents;
        if(events&UIControlEventTouchDown)[c sendActionsForControlEvents:UIControlEventTouchDown];
        if(events&UIControlEventTouchUpInside)[c sendActionsForControlEvents:UIControlEventTouchUpInside];
        else if(events&UIControlEventPrimaryActionTriggered)[c sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        return YES;
    }
    return [v accessibilityActivate];
}
static void RR69Move(RR69State *s,UIView *native,CGRect target,UIView *coordinates){
    if(!native.superview)return;
    RR69Observer *active=(id)[s.observers objectForKey:native];if(active.observing)return;
    if(![s.moves objectForKey:native])[s.moves setObject:@{@"tx":[NSValue valueWithCGAffineTransform:native.transform]} forKey:native];
    NSDictionary *record=[s.moves objectForKey:native];native.transform=[record[@"tx"] CGAffineTransformValue];
    CGPoint center=[coordinates convertPoint:CGPointMake(CGRectGetMidX(target),CGRectGetMidY(target)) toView:native.superview];
    CGRect local=[coordinates convertRect:target toView:native.superview];CGPoint old=native.center;
    CGAffineTransform tx=CGAffineTransformMakeScale(local.size.width/MAX(1,native.bounds.size.width),local.size.height/MAX(1,native.bounds.size.height));
    tx.tx=center.x-old.x;tx.ty=center.y-old.y;native.transform=tx;
}
static void RR69Observe(RR69State *s,RR69Button *b){
    UIView *native=b.native;if(!native)return;
    RR69Observer *o=(id)[s.observers objectForKey:native];
    if(!o){o=[RR69Observer new];o.owner=s;[native addGestureRecognizer:o];[s.observers setObject:o forKey:native];}
    if(!o.observing)o.button=b;
}
@implementation RR69Surface
RR69_PHYSICAL_LTR
- (UIView *)hitTest:(CGPoint)p withEvent:(UIEvent *)e {
    UIView *candidate=[super hitTest:p withEvent:e];RR69State *s=self.owner;
    if(candidate==self||candidate==nil){
        // The masked native bar and rail stay hittable. Swallow taps there so an
        // invisible native control never fires from a miss next to our buttons.
        if(CGRectContainsPoint(s.swallowBar,p)||(s.feed&&CGRectContainsPoint(s.swallowRail,p)))return self;
        return nil;
    }
    UIView *v=candidate;while(v&&v!=self&&![v isKindOfClass:RR69Button.class])v=v.superview;
    if([v isKindOfClass:RR69Button.class]){
        RR69Button *b=(id)v;
        if(b.portal&&b.native.window){
            RR69Observer *active=(id)[s.observers objectForKey:b.native];
            if(active.observing){CGPoint local=[self convertPoint:p toView:b.native];return [b.native hitTest:local withEvent:e]?:b.native;}
            RR69Move(s,b.native,[b convertRect:b.bounds toView:self],self);RR69Observe(s,b);
            UIView *hit=[b.native hitTest:[self convertPoint:p toView:b.native] withEvent:e];
            if(hit)return hit;
        }
    }
    return candidate;
}
@end
static const void *RR69Key=&RR69Key;
static BOOL RR69Tracking(UIWindow *w){return ((RR69State *)objc_getAssociatedObject(w,RR69Key)).tracking>0;}
static void RR69Mask(RR69State *s,UIView *v){
    if(!v||[v isKindOfClass:RR69View.class])return;
    if(![s.masks objectForKey:v]){[s.masks setObject:v.layer.mask?:(id)NSNull.null forKey:v];}
    if(![v.layer.mask.name isEqualToString:@"rr69.mask"]){CALayer *m=[CALayer layer];m.name=@"rr69.mask";m.frame=CGRectZero;v.layer.mask=m;}
}
static void RR69Release(RR69State *s){
    for(UIView *v in s.moves.keyEnumerator.allObjects){NSDictionary *r=[s.moves objectForKey:v];v.transform=[r[@"tx"] CGAffineTransformValue];}
    [s.moves removeAllObjects];
    for(UIView *v in s.narrowed.keyEnumerator.allObjects){NSDictionary *r=[s.narrowed objectForKey:v];v.bounds=[r[@"bounds"] CGRectValue];v.center=[r[@"center"] CGPointValue];}
    [s.narrowed removeAllObjects];
    for(UIView *v in s.masks.keyEnumerator.allObjects){id m=[s.masks objectForKey:v];if([v.layer.mask.name isEqualToString:@"rr69.mask"])v.layer.mask=m==NSNull.null?nil:m;}
    [s.masks removeAllObjects];
}

#pragma mark - Native discovery
static BOOL RR69Visible(UIView *v){
    if(!v.window)return NO;
    for(UIView *a=v;a;a=a.superview)if(a.hidden||a.alpha<.01)return NO;
    return !CGRectIsEmpty(CGRectIntersection([v convertRect:v.bounds toView:v.window],v.window.bounds));
}
static void RR69Find(UIView *v,NSMutableDictionary *d,NSMutableArray *maskAll,NSUInteger depth,NSUInteger *budget){
    if(!*budget||depth>60||[v isKindOfClass:RR69Surface.class])return;--*budget;
    NSString *n=NSStringFromClass(v.class);
    // Every native rail, music disc and feed header is masked, including the next and
    // previous cells, so none of them flashes during a swipe.
    if([@[@"TTKFeedRightInteractionStackView",@"AWEPlayInteractionMusicView",@"TikTokFeedTabControl",@"TTKSearchEntranceButton",@"TTKFeedTabCornerItemView",@"TTKFakeTabBar"] containsObject:n])[maskAll addObject:v];
    if(RR69Visible(v)){
        if([n isEqualToString:@"TTKTabBar"])d[@"bar"]=v;
        if([n isEqualToString:@"TTKFakeTabBar"]&&[v isKindOfClass:UITabBar.class])d[@"fake"]=v;
        if([n isEqualToString:@"TTKSearchEntranceButton"])d[@"search"]=v;
        if([n isEqualToString:@"TTKFeedRightInteractionStackView"]){
            UIWindow *w=v.window;CGRect r=[v convertRect:v.bounds toView:w];
            // The settled feed cell's rail is the one whose centre is on screen.
            if(CGRectContainsPoint(w.bounds,CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r)))&&!d[@"rail"])d[@"rail"]=v;
        }
        if([n isEqualToString:@"TikTokFeedTabControl"])d[@"title"]=v;
        if([n isEqualToString:@"AWEPlayInteractionMusicView"]&&!d[@"music"])d[@"music"]=v;
        if([@[@"AWEPlayInteractionMoreView",@"AWEFeedMoreButton",@"TTKFeedMoreButton"] containsObject:n])d[@"more"]=v;
    }
    for(UIView *c in [v.subviews copy])RR69Find(c,d,maskAll,depth+1,budget);
}
static void RR69RailButtons(UIView *v,NSMutableDictionary *d,NSUInteger depth){
    if(!v||depth>12)return;
    if([NSStringFromClass(v.class) isEqualToString:@"AWEFeedVideoButton"]){
        NSMutableString *id_=[NSMutableString new];
        for(NSString *key in @[@"imageNameString",@"accessibilityIdentifier",@"accessibilityLabel"]){id x=JKObject(v,key);if([x isKindOfClass:NSString.class])[id_ appendFormat:@" %@",x];}
        NSString *low=id_.lowercaseString;
        if([low containsString:@"repost"]||[low containsString:@"إعادة نشر"]||[low containsString:@"اعادة نشر"]){if(!d[@"repost"])d[@"repost"]=v;}
        else if([low containsString:@"more"]||[low containsString:@"ellipsis"]){if(!d[@"more"])d[@"more"]=v;}
        else {
            JKKind kind=JKKindOf(v);NSString *k=kind==JKKindLike?@"like":kind==JKKindComment?@"comment":kind==JKKindSave?@"save":kind==JKKindShare?@"share":nil;
            if(k&&!d[k])d[k]=v;
        }
    }
    for(UIView *c in v.subviews)RR69RailButtons(c,d,depth+1);
}
// Identity of a native tab control from stable strings it carries: identifiers,
// string properties, image names and its own title label. No positions.
static void RR69Strings(UIView *v,NSMutableString *out,NSUInteger depth){
    if(!v||depth>4)return;
    for(NSString *key in @[@"accessibilityIdentifier",@"accessibilityLabel",@"imageNameString",@"identifier",@"itemIdentifier",@"tabIdentifier",@"tabName",@"tabType",@"name",@"title",@"text"]){
        id x=JKObject(v,key);if([x isKindOfClass:NSString.class]&&[x length])[out appendFormat:@" %@",x];
    }
    for(UIView *c in v.subviews)RR69Strings(c,out,depth+1);
}
static NSInteger RR69TabFromString(NSString *raw){
    NSString *s=[raw stringByFoldingWithOptions:NSDiacriticInsensitiveSearch|NSCaseInsensitiveSearch locale:nil].lowercaseString;
    NSArray *table=@[
        @[@(RR69TabProfile),@[@"profile",@"tab_me",@"metab",@"الملف الشخصي",@"الملف",@"حسابي",@"profil",@"perfil"]],
        @[@(RR69TabInbox),@[@"inbox",@"message",@"البريد",@"الوارد",@"صندوق",@"الرسائل",@"posteingang",@"boite",@"bandeja"]],
        @[@(RR69TabFriends),@[@"friend",@"الأصدقاء",@"الاصدقاء",@"أصدقاء",@"اصدقاء",@"freunde",@"amis",@"amigos"]],
        @[@(RR69TabHome),@[@"home",@"الرئيسية",@"الرئيسيه",@"startseite",@"accueil",@"inicio"]]];
    for(NSArray *row in table)for(NSString *k in row[1]){
        if([s containsString:k])return [row[0] integerValue];
    }
    return NSNotFound;
}
static NSString *RR69TitleText(UIView *v,NSUInteger depth){
    if(!v||depth>4)return nil;
    if([v isKindOfClass:UILabel.class]&&((UILabel *)v).text.length)return ((UILabel *)v).text;
    for(UIView *c in v.subviews){NSString *t=RR69TitleText(c,depth+1);if(t)return t;}
    return nil;
}
// Returns natives indexed by RR69Tab (NSNull when missing).
static NSArray *RR69MapTabs(UIView *bar,UITabBar *fake,NSString **method,NSString **evidence){
    NSMutableArray *buttons=[NSMutableArray new];UIView *plus=nil;
    for(UIView *v in bar.subviews){NSString *n=NSStringFromClass(v.class);
        if([n isEqualToString:@"TTKTabBarButton"])[buttons addObject:v];
        else if([n isEqualToString:@"AWETabBarPlusButton"])plus=v;}
    NSMutableArray *out=[@[NSNull.null,NSNull.null,plus?:NSNull.null,NSNull.null,NSNull.null] mutableCopy];
    NSMutableString *ev=[NSMutableString new];
    if(buttons.count!=4||!plus){*method=@"missing";*evidence=[NSString stringWithFormat:@"buttons=%lu plus=%d",(unsigned long)buttons.count,plus!=nil];return out;}
    // 1. Stable identity strings.
    NSMutableDictionary *byIdentity=[NSMutableDictionary new];
    for(UIView *b in buttons){NSMutableString *str=[NSMutableString new];RR69Strings(b,str,0);[ev appendFormat:@"[%@]",str];
        NSInteger t=RR69TabFromString(str);if(t!=NSNotFound&&!byIdentity[@(t)])byIdentity[@(t)]=b;}
    if(byIdentity.count==4){for(NSNumber *k in byIdentity)out[k.integerValue]=byIdentity[k];*method=@"identity";*evidence=ev;return out;}
    // 2. Title equality with the logical item order of TTKFakeTabBar (Home, Friends, Inbox, Profile).
    if(fake.items.count==4){
        NSMutableDictionary *byTitle=[NSMutableDictionary new];
        for(UIView *b in buttons){NSString *t=RR69TitleText(b,0);if(!t.length)t=b.accessibilityLabel;
            for(NSUInteger i=0;i<4;i++)if(t.length&&[fake.items[i].title isEqualToString:t]){NSInteger tab=i<2?i:i+1;if(!byTitle[@(tab)])byTitle[@(tab)]=b;}}
        if(byTitle.count==4){for(NSNumber *k in byTitle)out[k.integerValue]=byTitle[k];*method=@"fake-bar-title";*evidence=ev;return out;}
    }
    // 3. Logical subview order (insertion order is not mirrored by RTL layout).
    NSInteger logical[4]={RR69TabHome,RR69TabFriends,RR69TabInbox,RR69TabProfile};
    for(NSUInteger i=0;i<4;i++)out[logical[i]]=buttons[i];
    *method=@"subview-order";*evidence=ev;return out;
}
static BOOL RR69Badge(UIView *v,NSUInteger depth){
    if(!v||depth>5)return NO;
    if(!v.hidden&&v.alpha>.01&&[NSStringFromClass(v.class).lowercaseString containsString:@"unreaddot"])return YES;
    for(UIView *c in v.subviews)if(RR69Badge(c,depth+1))return YES;return NO;
}
static UIImage *RR69FirstImage(UIView *v,NSUInteger depth){
    if(!v||depth>6)return nil;
    if([v isKindOfClass:UIImageView.class]&&((UIImageView *)v).image)return ((UIImageView *)v).image;
    for(UIView *c in v.subviews){UIImage *im=RR69FirstImage(c,depth+1);if(im)return im;}return nil;
}
// The pager can be a plain UICollectionView. Prefer a scroll ancestor of the
// actual interaction rail, then full-screen vertical pagers. No class-name gate.
static BOOL RR69PagerCandidate(UIScrollView *sv,UIWindow *w){
    if(!RR69Visible(sv)||!sv.scrollEnabled||sv.bounds.size.height< w.bounds.size.height*.5||
       sv.bounds.size.width<w.bounds.size.width*.8||sv.contentSize.height<=sv.bounds.size.height+1)return NO;
    for(UIResponder *r=sv;r&&r!=w;r=r.nextResponder){
        NSString *n=NSStringFromClass(r.class).lowercaseString;
        if([n containsString:@"comment"]||[n containsString:@"reply"]||[n containsString:@"profile"]||
           [n containsString:@"search"]||[n containsString:@"horizontal"]||[r isKindOfClass:RR69Surface.class])return NO;
    }
    return YES;
}
static UIScrollView *RR69FeedScroll(UIWindow *w){
    if(!w)return nil;
    UIScrollView *best=nil;CGFloat bestScore=0;NSMutableArray *q=[NSMutableArray arrayWithObject:w];
    for(NSUInteger i=0;i<q.count&&i<5000;i++){UIView *v=q[i];
        if([v isKindOfClass:RR69Surface.class])continue;
        NSString *name=NSStringFromClass(v.class);
        if([name isEqualToString:@"TTKFeedRightInteractionStackView"]||[name isEqualToString:@"AWEPlayInteractionMusicView"]){
            for(UIView *p=v.superview;p&&p!=w;p=p.superview)
                if([p isKindOfClass:UIScrollView.class]&&RR69PagerCandidate((id)p,w))return (id)p;
        }
        if([v isKindOfClass:UIScrollView.class]&&RR69PagerCandidate((id)v,w)){
            UIScrollView *sv=(id)v;
            BOOL feed=NO;
            for(UIResponder *r=v;r&&r!=w;r=r.nextResponder)
                if([NSStringFromClass(r.class).lowercaseString containsString:@"feed"]){feed=YES;break;}
            CGFloat score=sv.bounds.size.width*sv.bounds.size.height*(sv.pagingEnabled?4:1)*(feed?2:1);
            if((sv.pagingEnabled||feed)&&score>bestScore){best=sv;bestScore=score;}
        }
        [q addObjectsFromArray:v.subviews];
    }
    return best;
}

#pragma mark - Native long-press menu
// TikTok opens its own options panel (Not interested, Save video, speed, report...) from a
// UILongPressGestureRecognizer on the settled feed cell's interaction view. The Menu button
// sends that recognizer's own target/action (state Began, then Ended, at the video centre),
// so the original panel opens. No recognizer found -> the Menu button is hidden; it never
// falls back to the share sheet (that is the Send button).
static BOOL RR69IvarIs(Ivar v,char type){const char *e=v?ivar_getTypeEncoding(v):NULL;return e&&e[0]==type;}
static NSArray<NSArray *> *RR69Targets(UIGestureRecognizer *g){
    NSMutableArray *out=[NSMutableArray new];
    Ivar list=class_getInstanceVariable(UIGestureRecognizer.class,"_targets");
    if(!RR69IvarIs(list,'@'))return out;
    id targets=object_getIvar(g,list);if(![targets isKindOfClass:NSArray.class])return out;
    for(id t in targets){
        Ivar ti=class_getInstanceVariable(object_getClass(t),"_target"),ai=class_getInstanceVariable(object_getClass(t),"_action");
        if(!RR69IvarIs(ti,'@')||!RR69IvarIs(ai,':'))continue;
        id target=object_getIvar(t,ti);SEL action=*(SEL *)((uint8_t *)(__bridge void *)t+ivar_getOffset(ai));
        // Only TikTok's own handlers: skip this tweak's observers (TT48 comment-reaction observer, RR69*).
        NSString *cls=target?NSStringFromClass([target class]):@"";
        if([cls hasPrefix:@"TT48"]||[cls hasPrefix:@"RR69"])continue;
        if(target&&action&&[target respondsToSelector:action])[out addObject:@[target,NSStringFromSelector(action)]];
    }
    return out;
}
static NSString *RR69TargetNames(NSArray<NSArray *> *targets){
    NSMutableArray *names=[NSMutableArray new];for(NSArray *t in targets)[names addObject:[NSString stringWithFormat:@"%@.%@",NSStringFromClass([t[0] class]),t[1]]];
    return [names componentsJoinedByString:@","];
}
static UIView *RR69SettledCell(UIView *rail){
    UIWindow *w=rail.window;if(!w)return nil;CGFloat W=w.bounds.size.width,H=w.bounds.size.height;
    UIView *cell=rail.superview;
    while(cell&&cell!=w&&!(cell.bounds.size.width>=W*.95&&cell.bounds.size.height>=H*.6))cell=cell.superview;
    return cell==w?nil:cell;
}
static UILongPressGestureRecognizer *RR69MenuPress(UIView *rail,NSString **action){
    UIView *cell=RR69SettledCell(rail);UIWindow *w=rail.window;if(!cell)return nil;
    CGFloat W=w.bounds.size.width,H=w.bounds.size.height;
    UILongPressGestureRecognizer *best=nil;NSInteger bestScore=0;NSString *bestNames=nil;
    NSMutableArray *q=[NSMutableArray arrayWithObject:cell];
    for(NSUInteger i=0;i<q.count&&i<3000;i++){UIView *v=q[i];
        if([v isKindOfClass:RR69Surface.class]||[v isKindOfClass:RR69View.class]||[v isKindOfClass:RR69Button.class])continue;
        for(UIGestureRecognizer *g in v.gestureRecognizers){
            if(![g isKindOfClass:UILongPressGestureRecognizer.class]||!g.enabled||((UILongPressGestureRecognizer *)g).numberOfTouchesRequired!=1)continue;
            if(!RR69Visible(v))continue;
            CGRect r=[v convertRect:v.bounds toView:w];if(r.size.width<W*.5||r.size.height<H*.35)continue;
            NSArray *targets=RR69Targets(g);if(!targets.count)continue;
            NSString *names=RR69TargetNames(targets),*low=names.lowercaseString;
            // Hold-to-speed-up recognizers are not the options panel.
            if([low containsString:@"speed"]||[low containsString:@"fast"]||[low containsString:@"rate"]||[low containsString:@"accelerat"])continue;
            NSInteger score=1;NSString *cls=NSStringFromClass(v.class).lowercaseString;
            if([low containsString:@"longpress"]||[low containsString:@"panel"]||[low containsString:@"more"]||[low containsString:@"menu"]||[low containsString:@"option"])score+=4;
            if([cls containsString:@"interaction"]||[cls containsString:@"feed"]||[cls containsString:@"player"])score+=2;
            if(score>bestScore){best=(id)g;bestScore=score;bestNames=[NSString stringWithFormat:@"%@ on %@",names,NSStringFromClass(v.class)];}
        }
        [q addObjectsFromArray:v.subviews];}
    if(action)*action=bestNames;
    return best;
}
static UIGestureRecognizerState RR69FakeState;static CGPoint RR69FakePoint;
static UIGestureRecognizerState RR69FakeStateIMP(id self,SEL _cmd){return RR69FakeState;}
static CGPoint RR69FakeLocation(id self,SEL _cmd,UIView *view){
    UIWindow *w=((UIGestureRecognizer *)self).view.window;return view&&w?[w convertPoint:RR69FakePoint toView:view]:RR69FakePoint;
}
static CGPoint RR69FakeTouchLocation(id self,SEL _cmd,NSUInteger index,UIView *view){return RR69FakeLocation(self,_cmd,view);}
static NSUInteger RR69FakeTouches(id self,SEL _cmd){return 1;}
static Class RR69FakeClassIMP(id self,SEL _cmd){return class_getSuperclass(object_getClass(self));}
static Class RR69FakeClass(Class base){
    NSString *name=[@"RR69Press_" stringByAppendingString:NSStringFromClass(base)];
    Class c=NSClassFromString(name);if(c)return c;
    c=objc_allocateClassPair(base,name.UTF8String,0);if(!c)return nil;
    class_addMethod(c,@selector(state),(IMP)RR69FakeStateIMP,"q@:");
    class_addMethod(c,@selector(locationInView:),(IMP)RR69FakeLocation,"{CGPoint=dd}@:@");
    class_addMethod(c,@selector(locationOfTouch:inView:),(IMP)RR69FakeTouchLocation,"{CGPoint=dd}@:Q@");
    class_addMethod(c,@selector(numberOfTouches),(IMP)RR69FakeTouches,"Q@:");
    class_addMethod(c,@selector(class),(IMP)RR69FakeClassIMP,"#@:");
    objc_registerClassPair(c);return c;
}
static BOOL RR69FireLongPress(UILongPressGestureRecognizer *g){
    UIWindow *w=g.view.window;if(!w||!g.enabled)return NO;
    NSArray *targets=RR69Targets(g);if(!targets.count)return NO;
    Class orig=object_getClass(g);Class fake=[NSStringFromClass(orig) hasPrefix:@"NSKVO"]?nil:RR69FakeClass(orig);
    // Centre of the video (TikTok's side zones are hold-to-speed-up).
    RR69FakePoint=CGPointMake(w.bounds.size.width/2,w.bounds.size.height*.45);
    UIGestureRecognizerState states[2]={UIGestureRecognizerStateBegan,UIGestureRecognizerStateEnded};
    for(int i=0;i<2;i++){
        RR69FakeState=states[i];if(fake)object_setClass(g,fake);
        @try{for(NSArray *t in targets)((void(*)(id,SEL,id))objc_msgSend)(t[0],NSSelectorFromString(t[1]),g);}@catch(NSException *e){JKLog([@"reelsv2 menu exception " stringByAppendingString:e.reason?:@"?"]);}
        if(fake)object_setClass(g,orig);
    }
    return YES;
}

#pragma mark - Layout and scroll motion
static CGFloat RR69K(RR69State *s){return s.unit>0?s.unit:1;}
static CGRect RR69DockRect(RR69State *s){
    CGRect full=s.fullDock;
    if(s.scrollMode==RR69ScrollCircle&&s.collapsed&&s.feed){CGFloat d=full.size.height;return CGRectMake(CGRectGetMaxX(full)-d,full.origin.y,d,d);}
    return full;
}
static void RR69ApplyMotion(RR69State *s){
    CGFloat H=s.surface.bounds.size.height,W=s.surface.bounds.size.width;
    BOOL c=s.collapsed&&s.feed;RR69ScrollMode m=s.scrollMode;
    CGAffineTransform dockT=CGAffineTransformIdentity,railT=CGAffineTransformIdentity;CGFloat dockA=1,railA=1;
    if(c&&(m==RR69ScrollLight||m==RR69ScrollCircle)){railT=CGAffineTransformMakeScale(.84,.84);if(m==RR69ScrollLight)dockT=CGAffineTransformMakeScale(.84,.84);}
    if(c&&m==RR69ScrollHide){dockT=CGAffineTransformMakeTranslation(0,H-CGRectGetMinY(s.fullDock)+8);railT=CGAffineTransformMakeTranslation(W-(s.rail.center.x-s.rail.bounds.size.width/2)+8,0);dockA=0;railA=0;}
    if(c&&m==RR69ScrollFade){dockA=.3;railA=.3;}
    s.dock.transform=dockT;s.rail.transform=railT;s.dock.alpha=dockA;s.rail.alpha=railA;
    for(UIView *extra in @[s.creator,s.autoPanel]){
        extra.transform=railT;extra.alpha=railA;
        extra.userInteractionEnabled=!(c&&m==RR69ScrollHide);
        extra.accessibilityElementsHidden=c&&m==RR69ScrollHide;
    }
    BOOL circle=m==RR69ScrollCircle&&c;
    s.circleButton.alpha=circle?1:0;s.circleButton.userInteractionEnabled=circle;s.circleButton.accessibilityElementsHidden=!circle;
    s.selection.alpha=circle?0:1;
    for(RR69Button *t in s.tabs){t.alpha=circle?0:1;t.userInteractionEnabled=!circle;t.accessibilityElementsHidden=circle;}
}
static void RR69Layout(RR69State *s,BOOL animated){
    void (^work)(void)=^{
        CGRect dock=RR69DockRect(s);CGFloat k=RR69K(s);
        RR69Place(s.dock,dock);CGFloat radius=dock.size.height/2;s.dock.layer.cornerRadius=radius;
        CGRect inner=(CGRect){CGPointZero,dock.size};
        RR69Place(s.glass,inner);s.glass.layer.cornerRadius=radius;RR69Place(s.solid,inner);s.solid.layer.cornerRadius=radius;
        RR69Place(s.circleButton,inner);
        CGFloat slot=s.fullDock.size.width/5,h=s.fullDock.size.height;
        for(NSUInteger i=0;i<s.tabs.count;i++)RR69Place(s.tabs[i],CGRectMake(slot*i,0,slot,h));
        CGFloat selH=48*k,selW=MIN(slot+6*k,82*k);
        RR69Place(s.selection,CGRectMake(slot*s.activeTab+(slot-selW)/2,(h-selH)/2,selW,selH));s.selection.layer.cornerRadius=selH/2;
        RR69ApplyMotion(s);
    };
    if(animated)[UIView animateWithDuration:.5 delay:0 usingSpringWithDamping:.8 initialSpringVelocity:.3 options:UIViewAnimationOptionAllowUserInteraction|UIViewAnimationOptionBeginFromCurrentState animations:work completion:nil];
    else [UIView performWithoutAnimation:work];
}
static void RR69SetCollapsed(RR69State *s,BOOL collapsed){
    if(s.collapsed==collapsed)return;
    if(s.tracking){__weak RR69State *weak=s;s.afterTouch=^{RR69SetCollapsed(weak,collapsed);};return;}
    s.collapsed=collapsed;RR69Layout(s,YES);
}
static void RR69Scroll(UIScrollView *scroll,CGPoint previous){
    RR69State *s=objc_getAssociatedObject(scroll.window,RR69Key);
    if(!s||s.tracking||!s.feed||s.trackedPager!=scroll)return;
    CGFloat dx=scroll.contentOffset.x-previous.x,dy=scroll.contentOffset.y-previous.y;
    if(fabs(dy)<.1||fabs(dy)<=fabs(dx))return;
    // Offset updates can be driven by TikTok's pager while dragging/decelerating
    // are both false. Source identity, not UIKit's transient flags, is the gate.
    CGFloat bottom=MAX(-scroll.adjustedContentInset.top,scroll.contentSize.height-scroll.bounds.size.height+scroll.adjustedContentInset.bottom);
    if(scroll.contentOffset.y< -scroll.adjustedContentInset.top||scroll.contentOffset.y>bottom)return; // edge bounce
    RR69ScrollMode mode=RR69Mode();
    if(mode!=s.scrollMode){s.scrollMode=mode;s.collapsed=NO;RR69Layout(s,NO);}
    if(mode==RR69ScrollNone)return; // Default: fixed, no motion at all.
    // UIKit: increasing contentOffset.y means the user scrolls DOWN to the next video.
    if(mode==RR69ScrollFade)RR69SetCollapsed(s,YES);
    else RR69SetCollapsed(s,dy>0);
    if(mode==RR69ScrollHide)return; // Hide comes back only when the user scrolls up.
    NSUInteger generation=++s.scrollGeneration;__weak RR69State *weak=s;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.22*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        RR69State *st=weak;if(!st||st.scrollGeneration!=generation)return;RR69SetCollapsed(st,NO); // scrolling stopped
    });
}

// Observe the actual instance without replacing its delegate. bounds also covers
// UICollectionView/internal pager paths that bypass setContentOffset: entirely.
static char RR69OffsetContext;
@interface RR69FeedObserver:NSObject
@property(nonatomic,strong) UIScrollView *scroll;
@property(nonatomic,weak) RR69State *owner;
@property(nonatomic,strong) CADisplayLink *displayLink;
@property(nonatomic) CGPoint previous;
@property(nonatomic) CFTimeInterval lastMotion;
- (void)attach:(UIScrollView *)scroll;
- (void)stop;
@end
@implementation RR69FeedObserver
- (void)sample {
    UIScrollView *sv=self.scroll;
    if(!NSThread.isMainThread||!sv)return;
    CGPoint now=sv.contentOffset,old=self.previous;self.previous=now;
    if(!CGPointEqualToPoint(now,old)){self.lastMotion=CACurrentMediaTime();RR69Scroll(sv,old);}
}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)object change:(NSDictionary *)change context:(void *)context {
    if(context==&RR69OffsetContext){[self sample];return;}
    [super observeValueForKeyPath:key ofObject:object change:change context:context];
}
- (void)tick:(CADisplayLink *)link {
    [self sample];
    UIScrollView *sv=self.scroll;
    UIGestureRecognizerState state=sv.panGestureRecognizer.state;
    BOOL pan=state==UIGestureRecognizerStateBegan||state==UIGestureRecognizerStateChanged;
    if(!sv.window||!self.owner.feed||(!pan&&!sv.decelerating&&CACurrentMediaTime()-self.lastMotion>.3)){
        [self.displayLink invalidate];self.displayLink=nil;
    }
}
- (void)pan:(UIPanGestureRecognizer *)pan {
    [self sample];self.lastMotion=CACurrentMediaTime();
    if(!self.displayLink){
        self.displayLink=[CADisplayLink displayLinkWithTarget:self selector:@selector(tick:)];
        [self.displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
    }
}
- (void)background:(NSNotification *)note {
    [self.displayLink invalidate];self.displayLink=nil;
    self.owner.scrollGeneration++;RR69SetCollapsed(self.owner,NO);
}
- (void)stop {
    [self.displayLink invalidate];self.displayLink=nil;
    UIScrollView *old=self.scroll;
    if(old){
        [old removeObserver:self forKeyPath:@"contentOffset" context:&RR69OffsetContext];
        [old removeObserver:self forKeyPath:@"bounds" context:&RR69OffsetContext];
        [old.panGestureRecognizer removeTarget:self action:@selector(pan:)];
    }
    self.scroll=nil;self.owner.trackedPager=nil;
    [NSNotificationCenter.defaultCenter removeObserver:self];
}
- (void)attach:(UIScrollView *)scroll {
    if(self.scroll==scroll)return;
    [self stop];self.scroll=scroll;self.owner.trackedPager=scroll;self.previous=scroll.contentOffset;
    if(!scroll)return;
    [scroll addObserver:self forKeyPath:@"contentOffset" options:0 context:&RR69OffsetContext];
    [scroll addObserver:self forKeyPath:@"bounds" options:0 context:&RR69OffsetContext];
    [scroll.panGestureRecognizer addTarget:self action:@selector(pan:)];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(background:) name:UIApplicationDidEnterBackgroundNotification object:nil];
}
- (void)dealloc {[self stop];}
@end

#pragma mark - Build
static RR69Button *RR69Make(RR69State *s,UIView *parent,NSString *identifier,UIImage *image,CGFloat iconSize,BOOL rail){
    RR69Button *b=[RR69Button new];b.owner=s;b.rail=rail;b.iconSize=iconSize;b.identifier=identifier;b.accessibilityIdentifier=[@"reelsv2." stringByAppendingString:identifier];
    [b setIconImage:image];
    b.countLabel.font=[UIFont systemFontOfSize:13 weight:UIFontWeightSemibold];
    [parent addSubview:b];return b;
}
static void RR69Bind(RR69State *s,RR69Button *b,UIView *native,BOOL count){
    b.native=native;b.enabled=native!=nil||b.fallback!=nil;
    b.portal=native!=nil&&!RR69TakesActions(native);
    if(b.portal)RR69Observe(s,b);
    b.countLabel.text=count&&native?JKCountText(native,0):nil;
    b.accessibilityValue=b.countLabel.text;
}
static RR69Button *RR69HeaderLabel(RR69State *s,NSString *identifier,NSString *text,BOOL bold){
    RR69Button *b=RR69Make(s,s.surface,identifier,nil,0,NO);
    RR69Label *l=[RR69Label new];l.tag=1;l.text=text;l.textColor=bold?UIColor.whiteColor:[UIColor colorWithWhite:1 alpha:.6];
    l.font=[UIFont systemFontOfSize:22 weight:bold?UIFontWeightBold:UIFontWeightSemibold];l.textAlignment=NSTextAlignmentLeft;l.userInteractionEnabled=NO;
    l.layer.shadowColor=UIColor.blackColor.CGColor;l.layer.shadowOpacity=.25;l.layer.shadowRadius=3;l.layer.shadowOffset=CGSizeZero;
    [b addSubview:l];b.accessibilityLabel=text;return b;
}
__attribute__((visibility("default"))) void TTReference69Restore(UIWindow *w){
    RR69State *s=objc_getAssociatedObject(w,RR69Key);if(!s)return;
    [s.feedObserver stop];s.feedObserver=nil;
    s.afterTouch=nil;RR69Release(s);
    for(UIView *source in s.observers.keyEnumerator.allObjects)[source removeGestureRecognizer:[s.observers objectForKey:source]];
    [s.observers removeAllObjects];[s.surface removeFromSuperview];
    objc_setAssociatedObject(w,RR69Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static RR69State *RR69Create(UIWindow *w){
    RR69State *s=[RR69State new];
    s.masks=[NSMapTable weakToStrongObjectsMapTable];s.moves=[NSMapTable weakToStrongObjectsMapTable];s.narrowed=[NSMapTable weakToStrongObjectsMapTable];s.observers=[NSMapTable weakToStrongObjectsMapTable];
    s.surface=[RR69Surface new];s.surface.owner=s;s.surface.accessibilityIdentifier=@"reelsv2.surface";
    // Dark trait: Liquid Glass renders its dark variant, like Instagram's dark bar, over bright video.
    s.surface.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
    s.gradient=[RR69GradientView new];s.gradient.userInteractionEnabled=NO;s.gradient.alpha=.25;
    ((CAGradientLayer *)s.gradient.layer).colors=@[(id)[UIColor colorWithWhite:0 alpha:0].CGColor,(id)UIColor.blackColor.CGColor];
    [s.surface addSubview:s.gradient];
    s.rail=[RR69View new];s.rail.clipsToBounds=NO;s.rail.accessibilityIdentifier=@"reelsv2.rail";[s.surface addSubview:s.rail];
    s.dock=[RR69View new];s.dock.clipsToBounds=YES;s.dock.layer.cornerCurve=kCACornerCurveContinuous;s.dock.accessibilityIdentifier=@"reelsv2.dock";[s.surface addSubview:s.dock];
    s.solid=[RR69View new];s.solid.userInteractionEnabled=NO;s.solid.backgroundColor=RR69Solid();[s.dock addSubview:s.solid];
    s.glass=[[RR69EffectView alloc] initWithEffect:RR69GlassEffect(YES,NO)];s.glass.clipsToBounds=YES;s.glass.layer.cornerCurve=kCACornerCurveContinuous;[s.dock addSubview:s.glass];
    UIView *content=s.glass.contentView;
    s.selection=[RR69View new];s.selection.userInteractionEnabled=NO;[content addSubview:s.selection];
    s.tabs=[NSMutableArray new];NSArray *ids=@[@"home",@"friends",@"create",@"inbox",@"profile"];
    for(NSUInteger i=0;i<5;i++)[s.tabs addObject:RR69Make(s,content,ids[i],RR69Symbol(RR69TabSymbols(NO)[i],24,UIImageSymbolWeightMedium),27,NO)];
    s.circleButton=RR69Make(s,content,@"expand",nil,26,NO);
    __weak RR69State *weak=s;s.circleButton.fallback=^{RR69State *st=weak;st.collapsed=NO;RR69Layout(st,YES);};
    s.actions=[NSMutableArray new];
    NSArray *railIds=@[@"like",@"comment",@"repost",@"send",@"menu",@"music"];
    NSArray *railImages=@[RR69Symbol(@"heart",25,UIImageSymbolWeightSemibold),RR69Symbol(@"bubble.right",24,UIImageSymbolWeightSemibold),RR69Symbol(@"arrow.2.squarepath",23,UIImageSymbolWeightSemibold),RR69Symbol(@"paperplane",23,UIImageSymbolWeightSemibold),RR69MenuGlyph(29),[UIImage new]];
    for(NSUInteger i=0;i<6;i++){RR69Button *b=RR69Make(s,s.rail,railIds[i],railImages[i],29,YES);[s.actions addObject:b];}
    s.creator=RR69Make(s,s.surface,@"creator",nil,40,NO);
    s.creator.icon.layer.cornerRadius=20;s.creator.icon.clipsToBounds=YES;
    [s.actions addObject:s.creator];
    s.autoPanel=[RR69View new];s.autoPanel.accessibilityIdentifier=@"reelsv2.autoPanel";[s.surface addSubview:s.autoPanel];
    s.autoSwitch=[RR69AutoSwitch new];s.autoSwitch.accessibilityIdentifier=@"reelsv2.autoScroll";
    s.autoSwitch.onTintColor=UIColor.systemGreenColor;
    [s.autoSwitch addTarget:s.autoSwitch action:@selector(changed:) forControlEvents:UIControlEventValueChanged];
    [s.autoPanel addSubview:s.autoSwitch];
    s.autoLabel=[RR69Label new];s.autoLabel.textAlignment=NSTextAlignmentCenter;
    s.autoLabel.font=[UIFont systemFontOfSize:10 weight:UIFontWeightSemibold];s.autoLabel.textColor=UIColor.whiteColor;
    s.autoLabel.adjustsFontSizeToFitWidth=YES;s.autoLabel.minimumScaleFactor=.75;s.autoLabel.userInteractionEnabled=NO;
    s.autoLabel.layer.shadowColor=UIColor.blackColor.CGColor;s.autoLabel.layer.shadowOpacity=.7;s.autoLabel.layer.shadowRadius=2;
    [s.autoPanel addSubview:s.autoLabel];
    s.music=[RR69ImageView new];s.music.contentMode=UIViewContentModeScaleAspectFill;s.music.clipsToBounds=YES;s.music.layer.cornerRadius=6;s.music.layer.borderWidth=1.5;s.music.layer.borderColor=UIColor.whiteColor.CGColor;s.music.userInteractionEnabled=NO;[s.actions[5] addSubview:s.music];
    s.top=[NSMutableArray new];
    [s.top addObject:RR69Make(s,s.surface,@"header.create",RR69Symbol(@"plus",24,UIImageSymbolWeightMedium),26,NO)];
    [s.top addObject:RR69HeaderLabel(s,@"header.foryou",[@"\u200E" stringByAppendingString:[RR69Text(@"For You",@"لك") stringByAppendingString:@" \u200E⌄"]],YES)];
    [s.top addObject:RR69HeaderLabel(s,@"header.friends",RR69Text(@"Friends",@"الأصدقاء"),NO)];
    [s.top addObject:RR69Make(s,s.surface,@"header.search",RR69Symbol(@"magnifyingglass",22,UIImageSymbolWeightMedium),26,NO)];
    RR69ForceLTR(s.surface,0);
    objc_setAssociatedObject(w,RR69Key,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    return s;
}
static void RR69ApplyBackground(RR69State *s){
    RR69BarBackground bg=RR69Background();
    if(s.backgroundApplied&&bg==s.background)return;
    s.backgroundApplied=YES;s.background=bg;BOOL glass=bg==RR69BackgroundGlass;
    s.solid.hidden=glass;
    // Liquid Glass keeps its own material; Solid replaces it with Instagram's #181C1F.
    s.glass.effect=glass?RR69GlassEffect(YES,NO):nil;
    s.selection.backgroundColor=glass?[UIColor colorWithWhite:1 alpha:.18]:[UIColor colorWithRed:58/255.0 green:62/255.0 blue:66/255.0 alpha:1];
    for(RR69Button *b in s.actions){
        BOOL wantGlass=glass&&RR69HasLiquidGlass()&&b!=s.actions[5];
        if(wantGlass&&!b.glass){b.glass=[[RR69EffectView alloc] initWithEffect:RR69RailCircleEffect()];b.glass.userInteractionEnabled=NO;b.glass.clipsToBounds=YES;[b insertSubview:b.glass atIndex:0];}
        if(b.glass){b.glass.hidden=!wantGlass;b.glass.layer.cornerRadius=(b.iconSize+12)/2;}
        [b setNeedsLayout];
    }
}
static void RR69Diagnose(UIWindow *w,RR69State *s,NSString *method,NSString *evidence){
    static NSString *last;NSMutableString *narrow=[NSMutableString new];
    NSMutableArray *q=[NSMutableArray arrayWithObject:w];CGFloat W=w.bounds.size.width,H=w.bounds.size.height;
    for(NSUInteger i=0;i<q.count&&i<4000;i++){UIView *v=q[i];if([v isKindOfClass:RR69Surface.class])continue;
        NSString *n=NSStringFromClass(v.class);NSString *low=n.lowercaseString;
        if(([low containsString:@"player"]||[low containsString:@"cover"]||[low containsString:@"metal"]||[v.layer isKindOfClass:AVPlayerLayer.class])&&RR69Visible(v)){
            CGRect r=[v convertRect:v.bounds toView:w];
            if(r.size.width>40&&r.size.width<W*.8&&CGRectGetMaxY(r)>H*.5)[narrow appendFormat:@" %@@%d,%d,%d,%d",n,(int)r.origin.x,(int)r.origin.y,(int)r.size.width,(int)r.size.height];
        }
        [q addObjectsFromArray:v.subviews];}
    NSString *line=[NSString stringWithFormat:@"reelsv2 map=%@ menu=%@ active=%lu feed=%d glass=%d mode=%ld bg=%ld narrowVideo=%@ ids=%@",method,s.menuPath?:@"-",(unsigned long)s.activeTab,s.feed,RR69HasLiquidGlass(),(long)s.scrollMode,(long)s.background,narrow.length?narrow:@"none",evidence];
    if(![line isEqualToString:last]){last=line;JKLog(line);}
}
// Arabic captions are right-aligned and reach the screen edge (TikTok's own rail sits on
// the left in RTL). Keep them physically left of our right rail. Restored on release.
// Prefer a named native avatar view. Circular image fallback is restricted to
// the native action rail, so a random feed thumbnail cannot become the creator.
static UIView *RR69Creator(UIView *rail,NSUInteger depth){
    if(!rail||depth>6)return nil;
    NSString *name=NSStringFromClass(rail.class).lowercaseString;
    if([name containsString:@"avatar"]||[name containsString:@"headimage"])return rail;
    for(UIView *v in rail.subviews){UIView *found=RR69Creator(v,depth+1);if(found)return found;}
    if([rail isKindOfClass:UIImageView.class]&&rail.bounds.size.width>=32&&rail.bounds.size.width<=80&&rail.layer.cornerRadius>=rail.bounds.size.width*.4)return rail;
    return nil;
}
static UIView *RR69CreatorAction(UIView *image,UIView *rail){
    for(UIView *v=image;v&&v!=rail;v=v.superview){
        if(!v.userInteractionEnabled)continue;
        if(RR69TakesActions(v))return v;
        for(UIGestureRecognizer *g in v.gestureRecognizers)
            if(g.enabled&&[g isKindOfClass:UITapGestureRecognizer.class])return v;
    }
    return nil;
}
static void RR69ClearCaption(RR69State *s,UIView *rail,UIView *host,CGRect railRect){
    if(!rail||CGRectIsEmpty(railRect))return;
    CGFloat W=host.bounds.size.width,H=host.bounds.size.height,limit=CGRectGetMinX(railRect)-8*RR69K(s);
    UIView *cell=rail.superview;
    while(cell&&!(cell.bounds.size.width>=W*.95&&cell.bounds.size.height>=H*.6))cell=cell.superview;
    if(!cell)return;
    NSArray *names=@[@"AWEPlayInteractionAuthorView",@"AWEPlayInteractionDescriptionLabel",@"AWEPlayInteractionDescriptionScrollView",@"AWEFeedAnchorContainerView"];
    NSMutableArray *q=[NSMutableArray arrayWithObject:cell];
    for(NSUInteger i=0;i<q.count&&i<3000;i++){UIView *v=q[i];
        if(v==rail||[v isKindOfClass:RR69Surface.class])continue;
        if([names containsObject:NSStringFromClass(v.class)]&&RR69Visible(v)){
            CGRect r=[v convertRect:v.bounds toView:host];
            if(CGRectGetMaxX(r)>limit&&CGRectGetMinX(r)<limit-60&&CGRectGetMaxY(r)>CGRectGetMinY(railRect)&&CGRectGetMinY(r)<CGRectGetMaxY(railRect)+40){
                if(![s.narrowed objectForKey:v])[s.narrowed setObject:@{@"bounds":[NSValue valueWithCGRect:v.bounds],@"center":[NSValue valueWithCGPoint:v.center]} forKey:v];
                CGFloat w=limit-CGRectGetMinX(r),scale=v.bounds.size.width/MAX(1,r.size.width);
                CGRect b=v.bounds;b.size.width=w*scale;
                CGPoint c=[host convertPoint:CGPointMake(CGRectGetMinX(r)+w*v.layer.anchorPoint.x,CGRectGetMinY(r)+r.size.height*v.layer.anchorPoint.y) toView:v.superview];
                v.bounds=b;v.center=c;
                continue;
            }
        }
        [q addObjectsFromArray:v.subviews];}
}
// Full-screen video behind the floating bar: extend only the settled cell's full-width
// player chain down to the window bottom. Nothing narrow, nothing unclipped.
static void RR69Fill(UIWindow *w,CGFloat nativeBarTop){
    CGFloat H=w.bounds.size.height,W=w.bounds.size.width;if(H-nativeBarTop<20||H-nativeBarTop>160)return;
    NSMutableArray *q=[NSMutableArray arrayWithObject:w];
    for(NSUInteger i=0;i<q.count&&i<4000;i++){UIView *v=q[i];if([v isKindOfClass:RR69Surface.class])continue;
        NSString *n=NSStringFromClass(v.class);
        if([@[@"TTPlayerView",@"AWEPlayVideoPlayerControllerBackgroundView",@"TTKFeedPlayerContainerView"] containsObject:n]&&RR69Visible(v)){
            CGRect r=[v convertRect:v.bounds toView:w];
            if(r.size.width>=W*.95&&fabs(CGRectGetMaxY(r)-nativeBarTop)<4&&CGRectContainsPoint(w.bounds,CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r)))){
                for(UIView *p=v;p&&p!=w;p=p.superview){
                    CGRect pr=[p convertRect:p.bounds toView:w];if(CGRectGetMaxY(pr)>=H-2)break;
                    if(pr.size.width<W*.95||fabs(CGRectGetMaxY(pr)-nativeBarTop)>=4)break;
                    CGRect b=p.bounds;CGFloat dh=H-CGRectGetMaxY(pr);b.size.height+=dh;CGPoint c=p.center;c.y+=dh*p.layer.anchorPoint.y;p.bounds=b;p.center=c;
                }
            }
        }
        [q addObjectsFromArray:v.subviews];}
}
__attribute__((visibility("default"))) void TTReference69Apply(UIWindow *w){
    if(!NSThread.isMainThread||!w||w.hidden||w.bounds.size.width<200)return;
    RR69State *s=objc_getAssociatedObject(w,RR69Key);if(s.tracking)return;
    if(s)RR69Release(s);
    NSMutableDictionary *d=[NSMutableDictionary new];NSMutableArray *maskAll=[NSMutableArray new];NSUInteger budget=5000;RR69Find(w,d,maskAll,0,&budget);
    UIView *bar=d[@"bar"];UITabBar *fake=d[@"fake"];
    NSString *method=nil,*evidence=nil;NSArray *natives=bar?RR69MapTabs(bar,fake,&method,&evidence):nil;
    UIView *host=w.rootViewController.view;
    if(!bar||!host||[method isEqualToString:@"missing"]){if(s)TTReference69Restore(w);return;}
    if(!s)s=RR69Create(w);
    if(s.surface.superview!=host)[host addSubview:s.surface];else if(host.subviews.lastObject!=s.surface)[host bringSubviewToFront:s.surface];
    s.mappingMethod=method;s.bar=bar;s.fakeBar=fake;if(d[@"search"])s.search=d[@"search"];
    UIView *rail=d[@"rail"];s.feed=rail!=nil;
    if(!s.feedObserver){s.feedObserver=[RR69FeedObserver new];s.feedObserver.owner=s;}
    [s.feedObserver attach:s.feed?RR69FeedScroll(w):nil];
    CGFloat W=host.bounds.size.width,H=host.bounds.size.height,k=W/430.0;s.unit=k;
    RR69Place(s.surface,host.bounds);
    RR69ScrollMode mode=RR69Mode();if(mode!=s.scrollMode){s.scrollMode=mode;s.collapsed=NO;}
    if(!s.feed)s.collapsed=NO;
    RR69ApplyBackground(s);
    // Geometry from the 430x932 reference, scaled by width. Bottom-anchored.
    s.fullDock=CGRectMake(22*k,H-82*k,W-44*k,60*k);
    RR69Place(s.gradient,CGRectMake(0,H-111*k,W,111*k));s.gradient.hidden=!s.feed;
    CGFloat railTop=H-(932-445)*k;
    CGRect railRect=CGRectMake(385*k,railTop,29*k,375*k);RR69Place(s.rail,railRect);s.rail.hidden=!s.feed;
    // Native rail side is authoritative in both languages; no language-based
    // mirroring assumption. Keep the switch immediately above the creator.
    UIView *creator=RR69Creator(rail,0);CGFloat cx=CGRectGetMidX(railRect);
    if(rail){CGRect nr=[rail convertRect:rail.bounds toView:host];
        if(CGRectGetMidX(nr)<W*.25)cx=30*k;else if(CGRectGetMidX(nr)>W*.75)cx=W-30*k;}
    CGFloat creatorY=railTop-67*k;
    RR69Place(s.creator,CGRectMake(cx-22*k,creatorY,44*k,44*k));
    RR69Bind(s,s.creator,RR69CreatorAction(creator,rail),NO);s.creator.hidden=!s.feed||!creator;
    [s.creator setIconImage:RR69FirstImage(creator,0)];s.creator.iconSize=40*k;
    s.creator.accessibilityLabel=RR69Text(@"Creator profile",@"الملف الشخصي للمنشئ");
    RR69Place(s.autoPanel,CGRectMake(cx-32*k,creatorY-64*k,64*k,60*k));
    s.autoPanel.hidden=!s.feed||!creator;
    s.autoLabel.text=RR69Text(@"Auto-scroll",@"تمرير تلقائي");
    s.autoSwitch.accessibilityLabel=s.autoLabel.text;
    [s.autoSwitch setOn:[NSUserDefaults.standardUserDefaults boolForKey:@"tt.extra.autoScroll"] animated:NO];
    s.autoSwitch.accessibilityValue=s.autoSwitch.on?RR69Text(@"On",@"مفعّل"):RR69Text(@"Off",@"متوقف");
    s.autoSwitch.transform=CGAffineTransformMakeScale(.65*k,.65*k);
    RR69Place(s.autoSwitch,CGRectMake(6.5,4,51,31));
    RR69Place(s.autoLabel,CGRectMake(0,32*k,64*k,16*k));
    CGRect nativeBarRect=[bar convertRect:bar.bounds toView:host];
    s.swallowBar=CGRectUnion(nativeBarRect,CGRectMake(0,H-(82+8)*k,W,(82+8)*k));
    s.swallowRail=rail?CGRectInset([rail convertRect:rail.bounds toView:host],-6,-6):CGRectZero;
    // Tabs: identity-mapped natives, Instagram outline icons, filled when selected.
    NSUInteger active=RR69TabHome;
    if(fake.items.count==4&&fake.selectedItem){NSUInteger i=[fake.items indexOfObjectIdenticalTo:fake.selectedItem];if(i!=NSNotFound)active=i<2?i:i+1;}
    else for(NSUInteger i=0;i<5;i++){id n=natives[i];if([n isKindOfClass:UIControl.class]&&[(UIControl *)n isSelected]){active=i;break;}}
    if(active==RR69TabCreate)active=s.activeTab;
    s.activeTab=active;
    NSArray *titles=RR69TabTitles();
    for(NSUInteger i=0;i<5;i++){
        RR69Button *t=s.tabs[i];id n=natives[i];
        [t setIconImage:RR69Symbol(RR69TabSymbols(i==active)[i],24,i==active?UIImageSymbolWeightSemibold:UIImageSymbolWeightMedium)];t.iconSize=27*k;
        t.accessibilityLabel=titles[i];t.accessibilityTraits=UIAccessibilityTraitButton|(i==active?UIAccessibilityTraitSelected:0);
        RR69Bind(s,t,n==NSNull.null?nil:n,NO);
    }
    [s.circleButton setIconImage:RR69Symbol(RR69TabSymbols(YES)[active],24,UIImageSymbolWeightSemibold)];s.circleButton.iconSize=27*k;s.circleButton.accessibilityLabel=titles[active];
    s.tabs[RR69TabInbox].dot.hidden=!RR69Badge(natives[RR69TabInbox]==NSNull.null?nil:natives[RR69TabInbox],0);
    s.tabs[RR69TabProfile].dot.hidden=!RR69Badge(natives[RR69TabProfile]==NSNull.null?nil:natives[RR69TabProfile],0);
    // Double tap Home: back to the top, plus TikTok's own Home re-tap refresh (the second
    // tap itself reaches the native Home control).
    __weak RR69State *weak=s;__weak UIWindow *weakWindow=w;
    s.tabs[RR69TabHome].onTap=^{RR69State *st=weak;CFTimeInterval now=CACurrentMediaTime();
        if(st.activeTab==RR69TabHome&&now-st.lastHomeTap<.35){UIScrollView *feed=RR69FeedScroll(weakWindow);
            if(feed)[feed setContentOffset:CGPointMake(feed.contentOffset.x,-feed.adjustedContentInset.top) animated:YES];st.lastHomeTap=0;}
        else st.lastHomeTap=now;};
    // Rail: Like, Comment, Repost, Send, Menu, Music. Natives of the settled cell.
    NSMutableDictionary *r=[NSMutableDictionary new];RR69RailButtons(rail,r,0);
    UIView *share=r[@"share"];UIView *more=r[@"more"]?:d[@"more"];
    // Menu: TikTok's original long-press panel; else a real native "more" control; else hidden.
    NSString *menuAction=nil;UILongPressGestureRecognizer *press=s.feed?RR69MenuPress(rail,&menuAction):nil;
    NSString *menuPath=press?@"native-longpress":(more&&more!=share?@"native-more":@"hidden");
    s.menuPress=press;
    if(![menuPath isEqualToString:s.menuPath]||(menuAction&&![menuAction isEqualToString:s.menuAction])){
        if(s.feed)JKLog([NSString stringWithFormat:@"reelsv2 menu=%@ action=%@",menuPath,menuAction?:(more?NSStringFromClass(more.class):@"none")]);}
    s.menuPath=menuPath;s.menuAction=menuAction;
    RR69Button *menuButton=s.actions[4];
    menuButton.fallback=press?^{RR69State *st=weak;UILongPressGestureRecognizer *g=st.menuPress;
        BOOL fired=g&&RR69FireLongPress(g);JKLog([NSString stringWithFormat:@"reelsv2 menu=native-longpress fired=%d action=%@",fired,st.menuAction]);}:nil;
    UIView *menuNative=press?nil:([menuPath isEqualToString:@"native-more"]?more:nil);
    NSArray *bind=@[r[@"like"]?:NSNull.null,r[@"comment"]?:NSNull.null,(r[@"repost"]?:share)?:NSNull.null,share?:NSNull.null,menuNative?:NSNull.null,d[@"music"]?:NSNull.null];
    BOOL menuShown=s.feed&&![menuPath isEqualToString:@"hidden"];
    // Instagram spacing inside the 375pt column (icon tops relative to the column).
    // Without Menu the rail collapses to 4 buttons, still bottom-aligned above the sound.
    CGFloat lift=menuShown?0:54;
    CGFloat tops[]={0+lift,70+lift,143+lift,218+lift,291,337},heights[]={52,52,52,52,30,30};
    NSArray *railLabels=@[RR69Text(@"Like",@"إعجاب"),RR69Text(@"Comment",@"تعليق"),RR69Text(@"Repost",@"إعادة نشر"),RR69Text(@"Send",@"إرسال"),RR69Text(@"More",@"المزيد"),RR69Text(@"Sound",@"الصوت")];
    for(NSUInteger i=0;i<6;i++){
        RR69Button *b=s.actions[i];UIView *v=bind[i]==NSNull.null?nil:bind[i];
        BOOL count=i==0||i==1||i==3||(i==2&&r[@"repost"]!=nil);
        RR69Bind(s,b,v,count);b.hidden=i==4?!menuShown:(!s.feed||!v);b.accessibilityLabel=railLabels[i];
        b.iconSize=i==5?30*k:29*k;
        // 44pt touch target centred on the 29pt column, so the glass circle is never clipped.
        RR69Place(b,CGRectMake(-7.5*k,tops[i]*k,44*k,heights[i]*k));[b setNeedsLayout];
    }
    BOOL liked=[r[@"like"] isKindOfClass:UIControl.class]&&[(UIControl *)r[@"like"] isSelected];
    [s.actions[0] setIconImage:RR69SymbolColor(liked?@"heart.fill":@"heart",25,UIImageSymbolWeightSemibold,liked?[UIColor colorWithRed:1 green:.19 blue:.25 alpha:1]:UIColor.whiteColor)];
    s.music.image=RR69FirstImage(d[@"music"],0);RR69Place(s.music,CGRectMake(7.5*k,0,29*k,29*k));s.music.hidden=s.music.image==nil;
    if(!s.music.image)[s.actions[5] setIconImage:RR69Symbol(@"music.note",20,UIImageSymbolWeightSemibold)];else [s.actions[5] setIconImage:nil];
    // Header: + (Create), For You, Friends, Search. Physical left-to-right.
    CGFloat top=w.safeAreaInsets.top+6*k;
    RR69Place(s.top[0],CGRectMake(10*k,top,40*k,40*k));
    RR69Place(s.top[1],CGRectMake(100*k,top,120*k,40*k));
    RR69Place(s.top[2],CGRectMake(220*k,top,110*k,40*k));
    RR69Place(s.top[3],CGRectMake(W-50*k,top,40*k,40*k));
    for(NSUInteger i=1;i<=2;i++){UIView *l=[s.top[i] viewWithTag:1];RR69Place(l,s.top[i].bounds);}
    RR69Bind(s,s.top[0],natives[RR69TabCreate]==NSNull.null?nil:natives[RR69TabCreate],NO);
    RR69Bind(s,s.top[1],natives[RR69TabHome]==NSNull.null?nil:natives[RR69TabHome],NO);
    RR69Bind(s,s.top[2],natives[RR69TabFriends]==NSNull.null?nil:natives[RR69TabFriends],NO);
    RR69Bind(s,s.top[3],s.search.window?s.search:nil,NO);
    for(RR69Button *b in s.top)b.hidden=!s.feed;
    // Hide every native piece we replace. Masked, not removed: still invokable.
    RR69Mask(s,bar);for(UIView *v in maskAll)RR69Mask(s,v);
    if(rail)RR69Mask(s,rail);
    // Portal natives sit invisibly under our buttons; their recognizers get real touches.
    for(RR69Button *b in [[s.tabs arrayByAddingObjectsFromArray:s.actions] arrayByAddingObjectsFromArray:s.top])
        if(b.portal&&b.native&&!b.hidden)RR69Move(s,b.native,[b convertRect:b.bounds toView:s.surface],s.surface);
    RR69Layout(s,NO);
    RR69ForceLTR(s.surface,0);
    if(s.feed){RR69Fill(w,CGRectGetMinY(nativeBarRect));RR69ClearCaption(s,rail,host,railRect);}
    RR69Diagnose(w,s,method,evidence);
}
