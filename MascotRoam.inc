// Reuses the pet's existing visible-only 30 Hz animation. Discovery is bounded
// and infrequent; active hops only convert a handful of weak native view frames.
- (BOOL)playAreaVisible {
    // A video/controller is transient. The window is the persistent play area.
    return self.host && !self.host.hidden && self.host.alpha>=.01 &&
        self.host.bounds.size.width>0 && self.host.bounds.size.height>0;
}
- (BOOL)surfaceRect:(UIView *)view result:(CGRect *)result {
    if(!view || view.window!=self.host || view==self.sprite)return NO;
    CGRect r=[view convertRect:view.bounds toView:self.host];
    // UIView conversion incorporates native transforms, nested scroll offsets
    // and window coordinates without semantic RTL guesses or cached rectangles.
    if(!isfinite(r.origin.x)||!isfinite(r.origin.y)||r.size.width<20||r.size.width>110||r.size.height<20||r.size.height>135)return NO;
    CGRect visible=CGRectIntersection(r,self.host.bounds);
    for(UIView *p=view;p;p=p.superview){
        if(p.hidden || p.alpha<.01)return NO;
        if(p.clipsToBounds)visible=CGRectIntersection(visible,[p convertRect:p.bounds toView:self.host]);
        if(p==self.host)break;
    }
    if(CGRectIsNull(visible)||CGRectIsEmpty(visible)||visible.size.width<r.size.width*.8||visible.size.height<r.size.height*.8)return NO;
    CGFloat half=self.sprite.bounds.size.height/2;
    if(CGRectGetMinY(r)-half<[self topY] || CGRectGetMinY(r)-half>[self floorY])return NO;
    if(result)*result=r;
    return YES;
}
- (void)scanSurfaces {
    self.nextScan=self.time+2;
    NSHashTable *found=[NSHashTable weakObjectsHashTable];
    if(![self playAreaVisible]){self.weakSurfaces=found;return;}
    NSMutableArray *queue=[NSMutableArray arrayWithObject:self.host];
    NSUInteger i=0;
    while(i<queue.count && i<700 && found.count<8){
        UIView *view=queue[i++];
        if(view.hidden || view.alpha<.01 || [view isKindOfClass:TTJokerPetView.class])continue;
        NSString *name=NSStringFromClass(view.class);
        BOOL native=[name isEqualToString:@"AWEFeedVideoButton"] || [name isEqualToString:@"AWEPlayInteractionUserAvatarView"];
        NSString *label=(view.accessibilityIdentifier ?: view.accessibilityLabel ?: @"").lowercaseString;
        BOOL identified=native;
        if([view isKindOfClass:UIControl.class]){
            for(NSString *key in @[@"avatar",@"like",@"comment",@"share",@"bookmark",@"favorite",@"collect",@"digg"])
                if([label containsString:key]){identified=YES;break;}
        }
        CGRect r;
        if(identified && [self surfaceRect:view result:&r]){
            // Physical native geometry, never semantic leading/trailing. RTL may
            // put the very same native action column on the LEFT of the video.
            if(native || CGRectGetMidX(r)<self.host.bounds.size.width*.42 || CGRectGetMidX(r)>self.host.bounds.size.width*.58)[found addObject:view];
        }else{
            for(UIView *child in view.subviews){if(queue.count>=700)break;[queue addObject:child];}
        }
    }
    self.weakSurfaces=found;
}
- (NSArray<NSValue *> *)surfaces {
    NSMutableArray *rects=[NSMutableArray new];
    for(UIView *view in self.weakSurfaces){CGRect r;if([self surfaceRect:view result:&r])[rects addObject:[NSValue valueWithCGRect:r]];}
    return rects;
}
- (NSArray<UIView *> *)roamSurfaces {
    NSMutableArray *views=[NSMutableArray new];
    for(UIView *view in self.weakSurfaces)if([self surfaceRect:view result:NULL])[views addObject:view];
    // The lowest native control is the first step up from the tab bar.
    [views sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){
        CGFloat ay=[a convertRect:a.bounds toView:self.host].origin.y,by=[b convertRect:b.bounds toView:self.host].origin.y;
        return ay>by?NSOrderedAscending:ay<by?NSOrderedDescending:NSOrderedSame;
    }];
    return views;
}
- (CGRect)islandRect {
    UIWindow *window=(UIWindow *)self.host;
    if(![window isKindOfClass:UIWindow.class] || ![self playAreaVisible])return CGRectZero;
    return TTIslandRect(window.screen.bounds.size,window.bounds.size,window.safeAreaInsets);
}
- (void)hopToIsland {
    if(CGRectIsEmpty([self islandRect])){[self hopToSurface:nil];return;}
    [self hopToSurface:nil];self.roamIsland=YES;self.roamReturning=NO;self.roamDuration=1.05;
}
- (void)hopToSurface:(UIView *)target {
    self.roamIsland=NO;self.roamFree=NO;
    self.roamStart=self.sprite.center;self.roamTarget=target;self.roamReturning=target==nil;
    self.roamHopping=YES;self.roamPerched=NO;self.roamAge=0;
    self.roamDuration=.8;self.returningToFloor=NO;
    self.roamLastRect=CGRectZero;
    if(target)[self surfaceRect:target result:&_roamLastRect];
    [self begin:@"jump" duration:1.2];
}
- (CGRect)freeArea {
    UIEdgeInsets safe=self.host.safeAreaInsets;CGFloat half=self.sprite.bounds.size.height/2;
    return UIEdgeInsetsInsetRect(self.host.bounds,UIEdgeInsetsMake(safe.top+half,safe.left+half,safe.bottom+half,safe.right+half));
}
- (void)wander {
    [self hopToSurface:nil];self.roamFree=YES;self.roamReturning=NO;
    CGRect area=[self freeArea];
    // Cover left, center and right at multiple heights, with fresh jitter each visit.
    const CGFloat xs[]={.15,.85,.5,.15,.85,.5},ys[]={.25,.6,.15,.75,.25,.7};
    NSUInteger slot=self.freeVisits++%6;
    CGFloat x=xs[slot]+((NSInteger)[self random:101]-50)/1000.;
    CGFloat y=ys[slot]+((NSInteger)[self random:101]-50)/1000.;
    self.roamPoint=CGPointMake(CGRectGetMinX(area)+area.size.width*x,CGRectGetMinY(area)+area.size.height*y);
    self.roamDuration=1.3+[self random:110]/100.;
}
- (BOOL)advanceRoaming:(CGFloat)dt {
    if(!self.roamHopping && !self.roamPerched)return NO;
    CGRect r=CGRectZero;
    // Cancellation consumes this frame. Running floor physics immediately can
    // overwrite the fall with a bounce before callers observe the cancelled hop.
    if(!self.roamTarget && !self.roamReturning && !self.roamIsland && !self.roamFree){[self dropToFloor];return YES;}
    if(self.roamIsland){
        r=[self islandRect];
        if(CGRectIsEmpty(r)){[self dropToFloor];return YES;}
    }else if(self.roamTarget){
        if(![self surfaceRect:self.roamTarget result:&r] ||
           (!CGRectIsEmpty(self.roamLastRect) && hypot(CGRectGetMidX(r)-CGRectGetMidX(self.roamLastRect),CGRectGetMidY(r)-CGRectGetMidY(self.roamLastRect))>100)){
            [self dropToFloor];return YES;
        }
        self.roamLastRect=r;
    }else if(self.roamPerched && !self.roamFree){[self dropToFloor];return YES;}
    CGFloat half=self.sprite.bounds.size.height/2;
    CGPoint destination=self.roamTarget?CGPointMake(CGRectGetMidX(r),CGRectGetMinY(r)-half):CGPointMake(self.host.bounds.size.width*.6,[self floorY]);
    if(self.roamFree)destination=self.roamPoint;
    if(self.roamIsland)destination=CGPointMake(CGRectGetMidX(r),CGRectGetMaxY(r)+half);
    destination.x=MAX(half,MIN(self.host.bounds.size.width-half,destination.x));
    if(self.roamHopping){
        self.roamAge+=dt;CGFloat t=MIN(1,self.roamAge/self.roamDuration);
        CGFloat ease=t*t*(3-2*t);
        CGPoint p=CGPointMake(self.roamStart.x+(destination.x-self.roamStart.x)*ease,
            self.roamStart.y+(destination.y-self.roamStart.y)*ease-sin(t*M_PI)*55);
        CGRect area=[self freeArea];
        p.y=MAX(self.roamIsland?CGRectGetMaxY(r)+half:[self topY],MIN(self.roamFree?CGRectGetMaxY(area):[self floorY],p.y));
        if(self.roamFree)p.x=MAX(CGRectGetMinX(area),MIN(CGRectGetMaxX(area),p.x));
        self.direction=destination.x>=self.roamStart.x?1:-1;
        self.sprite.center=p;[self updateSprite:@"jump"];
        if(t>=1){
            self.roamHopping=NO;
            if(self.roamTarget || self.roamIsland || self.roamFree){
                self.roamPerched=YES;self.roamVisits++;self.roamWait=1.4+[self random:80]/100.;
                if(self.roamFree)self.roamWait=.5+[self random:160]/100.;
                NSArray *poses=@[@"sit",@"lookup",@"spin",@"dangle"];
                [self begin:self.roamIsland?@"dangle":poses[(self.roamVisits-1)%poses.count] duration:self.roamWait];
            }else{
                self.nextRoam=self.time+5;self.nextFree=MIN(self.nextFree,self.time+2);[self begin:@"stand" duration:1];
            }
        }
        return YES;
    }
    // Hold feet to the live native button as it moves, without changing the
    // control, its gestures, transform, alpha, hierarchy or touch targets.
    self.sprite.center=destination;[self updateSprite:self.behavior];
    self.roamWait-=dt;
    if(self.roamWait<=0){
        if(self.roamFree){
            NSArray *targets=[self roamSurfaces];
            if(self.freeVisits%3==0){
                self.nextFree=self.time+6+[self random:500]/100.;
                self.roamVisits=0;[self hopToSurface:targets.firstObject];
            }else [self wander];
            return YES;
        }
        if(self.roamIsland){[self hopToSurface:nil];return YES;}
        NSArray *targets=[self roamSurfaces];UIView *next=nil;
        if(self.roamVisits<5){
            for(UIView *candidate in targets){
                CGRect candidateRect;if(candidate==self.roamTarget || ![self surfaceRect:candidate result:&candidateRect])continue;
                if(CGRectGetMinY(candidateRect)<CGRectGetMinY(r)-8){next=candidate;break;}
            }
        }
        if(!next && !CGRectIsEmpty([self islandRect]))[self hopToIsland];
        else [self hopToSurface:next];
    }
    return YES;
}
