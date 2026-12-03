// Device evidence: TTKTabBar owns four TTKTabBarButton controls and one
// AWETabBarPlusButton. TTKFakeTabBar contains no real destinations.
// Keep native controls, targets, gesture recognizers, labels, badges and icons.
@interface AG66State : NSObject
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *views;
@property(nonatomic,strong) UIVisualEffectView *glass;
@property(nonatomic,strong) UIColor *background;
@property(nonatomic) BOOL opaque,clips;
@end
@implementation AG66State
@end
static const void *AG66Key=&AG66Key,*AG66Busy=&AG66Busy,*AG66GlassKey=&AG66GlassKey;
static void AG66Restore(UIView *bar) {
    AG66State *s=objc_getAssociatedObject(bar,AG66Key);if(!s)return;
    for(UIView *v in s.views.keyEnumerator.allObjects){
        NSArray *a=[s.views objectForKey:v];
        v.alpha=[a[0] doubleValue];v.frame=[a[1] CGRectValue];
        v.layer.sublayerTransform=[a[2] CATransform3DValue];
    }
    bar.backgroundColor=s.background;bar.opaque=s.opaque;bar.clipsToBounds=s.clips;
    objc_setAssociatedObject(bar,AG66Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void AG66Save(AG66State *s,UIView *v) {
    if(![s.views objectForKey:v])[s.views setObject:@[@(v.alpha),[NSValue valueWithCGRect:v.frame],[NSValue valueWithCATransform3D:v.layer.sublayerTransform]] forKey:v];
}
static UIVisualEffect *AG66Effect(void) {
    // Public API, runtime lookup keeps iOS 15 compatibility and older SDK builds.
    Class c=NSClassFromString(@"UIGlassEffect");SEL make=NSSelectorFromString(@"effectWithStyle:");
    if(@available(iOS 26.0,*)) {
        if([c respondsToSelector:make]) {
            // UIGlassEffectStyleRegular=0, Apple's standard tab bar material.
            id e=((id(*)(id,SEL,NSInteger))objc_msgSend)(c,make,0);
            if([e isKindOfClass:UIVisualEffect.class])return e;
        }
    }
    return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemChromeMaterial];
}
static void AG66Apply(UIView *bar) {
    if(![NSStringFromClass(bar.class) isEqualToString:@"TTKTabBar"] ||
       [objc_getAssociatedObject(bar,AG66Busy) boolValue])return;
    objc_setAssociatedObject(bar,AG66Busy,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try {
        // Release the previous Alaa-style imitation before taking ownership.
        if(TTGEnabled() && TTGStyle()==0)JK59Dock(bar,NO);
        UIVisualEffectView *reuse=objc_getAssociatedObject(bar,AG66GlassKey);
        AG66Restore(bar);
        if(!TTGEnabled() || TTGStyle()!=0 || !bar.window || bar.hidden){
            [reuse removeFromSuperview];objc_setAssociatedObject(bar,AG66GlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;
        }
        NSMutableArray<UIView *> *buttons=[NSMutableArray array];
        for(UIView *v in bar.subviews){NSString *n=NSStringFromClass(v.class);
            if([n isEqualToString:@"TTKTabBarButton"] || [n isEqualToString:@"AWETabBarPlusButton"])[buttons addObject:v];
        }
        if(buttons.count!=5 || bar.bounds.size.width<200 || bar.bounds.size.height<49){[reuse removeFromSuperview];return;}
        [buttons sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){
            return a.frame.origin.x<b.frame.origin.x?NSOrderedAscending:(a.frame.origin.x>b.frame.origin.x?NSOrderedDescending:NSOrderedSame);
        }];
        if(![NSStringFromClass(buttons[2].class) isEqualToString:@"AWETabBarPlusButton"]){[reuse removeFromSuperview];return;}
        AG66State *s=[AG66State new];s.views=[NSMapTable weakToStrongObjectsMapTable];
        s.background=bar.backgroundColor;s.opaque=bar.opaque;s.clips=bar.clipsToBounds;
        s.glass=reuse?:[[UIVisualEffectView alloc] initWithEffect:AG66Effect()];
        objc_setAssociatedObject(bar,AG66GlassKey,s.glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        objc_setAssociatedObject(bar,AG66Key,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        bar.backgroundColor=UIColor.clearColor;bar.opaque=NO;bar.clipsToBounds=NO;
        for(UIView *v in [bar.subviews copy]) {
            if(v==s.glass || [buttons containsObject:v])continue;
            NSString *n=NSStringFromClass(v.class);
            // Exact device-observed background classes, never descend into buttons.
            BOOL backdrop=[v isKindOfClass:UIVisualEffectView.class] ||
                [n containsString:@"TabBarBackgroundView"] || [n isEqualToString:@"TTKTabBarBlurView"] ||
                [n containsString:@"UITabBarItemPlatterView"] ||
                (v.bounds.size.height<=1 && v.bounds.size.width>bar.bounds.size.width*.8);
            if(backdrop){AG66Save(s,v);v.alpha=0;}
        }
        CGFloat w=bar.bounds.size.width,h=MIN(62,bar.bounds.size.height);
        CGFloat inset=TTGFloating()?16:0;
        CGRect pill=CGRectMake(inset,MAX(0,bar.bounds.size.height-bar.window.safeAreaInsets.bottom-h+13),w-inset*2,h);
        // Never put controls below the native hit-test region on older devices.
        pill.origin.y=MIN(pill.origin.y,MAX(0,bar.bounds.size.height-h));
        UIVisualEffectView *glass=s.glass;glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;
        glass.frame=pill;glass.layer.cornerRadius=TTGFloating()?h/2:0;
        glass.layer.cornerCurve=kCACornerCurveContinuous;glass.clipsToBounds=YES;
        TTGCapsule(glass,TTGFloating());
        if(UIAccessibilityIsReduceTransparencyEnabled())glass.contentView.backgroundColor=UIColor.secondarySystemBackgroundColor;
        else glass.contentView.backgroundColor=UIColor.clearColor;
        if(glass.superview!=bar)[bar insertSubview:glass atIndex:0];
        else if(bar.subviews.firstObject!=glass)[bar sendSubviewToBack:glass];
        // Adapt the real controls' frames, so UIKit's normal hit-testing remains
        // aligned with the visuals. No synthetic taps or replacement targets.
        CGFloat slot=(pill.size.width-8)/5;
        for(NSUInteger i=0;i<buttons.count;i++) {
            UIView *b=buttons[i];AG66Save(s,b);
            CGFloat bh=MIN(49,pill.size.height);
            b.layer.sublayerTransform=CATransform3DIdentity;
            b.frame=CGRectMake(pill.origin.x+4+slot*i,pill.origin.y+(h-bh)/2,slot,bh);
            [b setNeedsLayout];[b layoutIfNeeded];
        }
        // Preserve existing optional glass adjustment and custom bar color tools.
        JK61Register(glass,nil,@"apple-native-dock");JK61BarApply(bar);
    } @catch(__unused NSException *exception) {AG66Restore(bar);[objc_getAssociatedObject(bar,AG66GlassKey) removeFromSuperview];}
    @finally {objc_setAssociatedObject(bar,AG66Busy,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
}
