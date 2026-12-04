// Device evidence: TTKTabBar owns four TTKTabBarButton controls and one
// AWETabBarPlusButton. TTKFakeTabBar contains no real destinations.
// Keep native controls, targets, gesture recognizers, labels, badges and icons.
@interface AG66State : NSObject
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *views;
@property(nonatomic,strong) UIVisualEffectView *glass;
@property(nonatomic,strong) NSMapTable<CALayer *,NSArray *> *paint;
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
    for(CALayer *l in s.paint.keyEnumerator.allObjects){
        NSArray *a=[s.paint objectForKey:l];
        l.backgroundColor=a[0]==NSNull.null?NULL:(__bridge CGColorRef)a[0];
        l.contents=a[1]==NSNull.null?nil:a[1];l.shadowOpacity=[a[2] floatValue];l.opacity=[a[3] floatValue];
    }
    bar.backgroundColor=s.background;bar.opaque=s.opaque;bar.clipsToBounds=s.clips;
    objc_setAssociatedObject(bar,AG66Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void AG66Save(AG66State *s,UIView *v) {
    if(![s.views objectForKey:v])[s.views setObject:@[@(v.alpha),[NSValue valueWithCGRect:v.frame],[NSValue valueWithCATransform3D:v.layer.sublayerTransform]] forKey:v];
}
// Track only properties we own. Weak keys never retain recycled native trees.
static void AG66Paint(AG66State *s,CALayer *l,BOOL hide) {
    if(!s.paint)s.paint=[NSMapTable weakToStrongObjectsMapTable];
    if(![s.paint objectForKey:l])[s.paint setObject:@[l.backgroundColor?(__bridge id)l.backgroundColor:NSNull.null,l.contents?:NSNull.null,@(l.shadowOpacity),@(l.opacity)] forKey:l];
    if(hide)l.opacity=0;
    else {l.backgroundColor=NULL;l.contents=nil;l.shadowOpacity=0;}
}
static BOOL AG66Wide(CGRect r,CGFloat w) {return r.size.width>=w*.8 && r.size.height>0;}
static void AG66BarLayers(AG66State *s,CALayer *layer,UIView *bar,NSUInteger depth,NSUInteger *budget) {
    if(depth>8 || !*budget)return;--*budget;
    for(CALayer *l in [layer.sublayers copy]) {
        if(!*budget)break;--*budget;
        // A UIView's layer belongs to that view. View traversal handles it, never
        // recurse through a native button, badge, icon, or our own glass material.
        if([l.delegate isKindOfClass:UIView.class])continue;
        CGRect r=[l convertRect:l.bounds toLayer:bar.layer];
        BOOL wide=AG66Wide(r,bar.bounds.size.width)&&r.size.height<=bar.bounds.size.height*3&&
            CGRectGetMaxY(r)>=-bar.bounds.size.height&&r.origin.y<=bar.bounds.size.height;
        if(wide)AG66Paint(s,l,YES);
        else AG66BarLayers(s,l,bar,depth+1,budget);
    }
}
static void AG66BarBackdrop(AG66State *s,UIView *v,UIView *bar,NSArray *buttons,NSUInteger depth,NSUInteger *budget) {
    if(depth>8 || !*budget || v==s.glass || [buttons containsObject:v] ||
       [v isKindOfClass:UIControl.class] || [v isKindOfClass:UILabel.class])return;
    --*budget;
    CGRect r=[v convertRect:v.bounds toView:bar];
    BOOL wide=AG66Wide(r,bar.bounds.size.width)&&r.size.height<=bar.bounds.size.height*3;
    if(wide) {
        AG66Paint(s,v.layer,NO);
        if([v isKindOfClass:UIVisualEffectView.class] || [v isKindOfClass:UIImageView.class]){AG66Save(s,v);v.alpha=0;return;}
    }
    AG66BarLayers(s,v.layer,bar,0,budget);
    for(UIView *c in [v.subviews copy]){if(!*budget)break;AG66BarBackdrop(s,c,bar,buttons,depth+1,budget);}
}
// Inspector evidence places the player under AWEPlayVideoPlayerControllerBackgroundView,
// separate from TTKFeedInteractionBackgroundView and the interaction main view.
// Touch only the latter exact scopes. No video/player traversal, caption mutations,
// replacement gradient, or whole-window search.
static const void *AG66CaptionKey=&AG66CaptionKey;
static BOOL AG66BottomRect(CGRect r,CGRect bounds) {
    return AG66Wide(r,bounds.size.width)&&r.size.height<=bounds.size.height*.45&&
        CGRectGetMidY(r)>bounds.size.height*.6&&CGRectGetMaxY(r)>=bounds.size.height*.8;
}
static void AG66CaptionLayers(AG66State *s,CALayer *parent,UIView *scope,NSUInteger depth,NSUInteger *budget) {
    if(depth>6 || !*budget)return;--*budget;
    for(CALayer *l in [parent.sublayers copy]) {
        if(!*budget)break;--*budget;
        if([l.delegate isKindOfClass:UIView.class])continue;
        CGRect r=[l convertRect:l.bounds toLayer:scope.layer];
        BOOL bottom=AG66BottomRect(r,scope.bounds);
        BOOL bottomGradient=NO;
        if([l isKindOfClass:CAGradientLayer.class]) {
            CAGradientLayer *g=(id)l;
            if(g.colors.count>=2&&g.startPoint.y<g.endPoint.y&&AG66Wide(r,scope.bounds.size.width)&&CGRectGetMaxY(r)>=scope.bounds.size.height*.8) {
                bottomGradient=CGColorGetAlpha((__bridge CGColorRef)g.colors.firstObject)<.01&&CGColorGetAlpha((__bridge CGColorRef)g.colors.lastObject)>0;
            }
        }
        NSString *name=l.name.lowercaseString;
        BOOL decoration=[l isKindOfClass:CAGradientLayer.class]||l.contents||[name containsString:@"shadow"]||[name containsString:@"mask"];
        if((bottom&&decoration)||bottomGradient)AG66Paint(s,l,YES);
        else AG66CaptionLayers(s,l,scope,depth+1,budget);
    }
}
static void AG66CaptionRestore(UIView *v) {
    AG66State *s=objc_getAssociatedObject(v,AG66CaptionKey);if(!s)return;
    for(UIView *c in s.views.keyEnumerator.allObjects)c.alpha=[[s.views objectForKey:c][0] doubleValue];
    for(CALayer *l in s.paint.keyEnumerator.allObjects){NSArray *a=[s.paint objectForKey:l];l.backgroundColor=a[0]==NSNull.null?NULL:(__bridge CGColorRef)a[0];l.contents=a[1]==NSNull.null?nil:a[1];l.shadowOpacity=[a[2] floatValue];l.opacity=[a[3] floatValue];}
    objc_setAssociatedObject(v,AG66CaptionKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void AG66CaptionApply(UIView *v) {
    NSString *n=NSStringFromClass(v.class);
    if(![@[@"TTKFeedInteractionRootView",@"TTKFeedInteractionMainView",@"TTKFeedInteractionBackgroundView"] containsObject:n])return;
    AG66CaptionRestore(v);
    if(!RC67HookAllowed(n)||!TTGEnabled()||!PB(@"alaa_tt_hide_caption_gradient",YES)||!v.window)return;
    AG66State *s=[AG66State new];s.views=[NSMapTable weakToStrongObjectsMapTable];
    objc_setAssociatedObject(v,AG66CaptionKey,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSUInteger budget=192;AG66CaptionLayers(s,v.layer,v,0,&budget);
    for(UIView *c in [v.subviews copy]) {
        if(!budget)break;--budget;
        // Only standalone bottom decoration, never labels, caption stacks, native
        // controls, full-size background/player/cover views or commerce overlays.
        if(([c isKindOfClass:UIImageView.class]||[c isKindOfClass:UIVisualEffectView.class]||c.class==UIView.class)&&
           c.subviews.count==0&&!c.gestureRecognizers.count&&!c.isAccessibilityElement&&
           AG66BottomRect(c.frame,v.bounds)) {AG66Save(s,c);c.alpha=0;}
    }
}
static UIVisualEffect *AG66Effect(void) {
    if(TTGStyle()==1)return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemThinMaterialDark];
    if(TTGStyle()==2)return [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialLight];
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
static void AG67Labels(AG66State *s,UIView *v,NSUInteger depth) {
    if(depth>4)return;
    if([v isKindOfClass:UILabel.class]){AG66Save(s,v);if(TTGNoLabels())v.alpha=0;return;}
    for(UIView *c in v.subviews)AG67Labels(s,c,depth+1);
}
static void AG66Apply(UIView *bar) {
    if(![NSStringFromClass(bar.class) isEqualToString:@"TTKTabBar"] ||
       [objc_getAssociatedObject(bar,AG66Busy) boolValue])return;
    objc_setAssociatedObject(bar,AG66Busy,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try {
        // Release the previous Alaa-style imitation before taking ownership.
        if(TTGEnabled())JK59Dock(bar,NO);
        UIVisualEffectView *reuse=objc_getAssociatedObject(bar,AG66GlassKey);
        AG66Restore(bar);
        if(!RC67HookAllowed(@"TTKTabBar") || !TTGEnabled() || !bar.window || bar.hidden){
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
        NSUInteger budget=192;
        AG66BarBackdrop(s,bar,bar,buttons,0,&budget);
        // Native short wrapper paint can outlive the bar's own background.
        UIView *wrapper=bar.superview;
        if(wrapper && wrapper.bounds.size.height<=bar.bounds.size.height+20 &&
           [NSStringFromClass(wrapper.class) containsString:@"TabBar"])AG66Paint(s,wrapper.layer,NO);
        CGFloat w=bar.bounds.size.width,h=MIN(RC67Number(@"capsule_height",62),bar.bounds.size.height);
        CGFloat inset=TTGFloating()?RC67Number(@"capsule_inset",16):0;
        CGRect pill=CGRectMake(inset,MAX(0,bar.bounds.size.height-bar.window.safeAreaInsets.bottom-h+13),w-inset*2,h);
        // Never put controls below the native hit-test region on older devices.
        pill.origin.y=MIN(pill.origin.y,MAX(0,bar.bounds.size.height-h));
        UIVisualEffectView *glass=s.glass;glass.effect=AG66Effect();glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;
        glass.tag=0x61A55;glass.frame=pill;glass.layer.cornerRadius=TTGFloating()?MIN(RC67Number(@"corner_radius",h/2),h/2):0;
        glass.layer.cornerCurve=kCACornerCurveContinuous;glass.clipsToBounds=YES;
        if(!RC67Read()[@"corner_radius"])TTGCapsule(glass,TTGFloating());
        else if([glass respondsToSelector:NSSelectorFromString(@"setCornerConfiguration:")])
            ((void(*)(id,SEL,id))objc_msgSend)(glass,NSSelectorFromString(@"setCornerConfiguration:"),nil);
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
            [b setNeedsLayout];[b layoutIfNeeded];AG67Labels(s,b,0);
        }
        // Preserve existing optional glass adjustment and custom bar color tools.
        JK61Register(glass,nil,@"apple-native-dock");JK61BarApply(bar);RC67Material(glass);
    } @catch(__unused NSException *exception) {AG66Restore(bar);[objc_getAssociatedObject(bar,AG66GlassKey) removeFromSuperview];}
    @finally {objc_setAssociatedObject(bar,AG66Busy,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
}
