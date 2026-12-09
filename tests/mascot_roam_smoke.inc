{
    for(NSValue *size in @[[NSValue valueWithCGSize:CGSizeMake(393,852)],[NSValue valueWithCGSize:CGSizeMake(430,932)],[NSValue valueWithCGSize:CGSizeMake(402,874)],[NSValue valueWithCGSize:CGSizeMake(440,956)]]){
        CGSize screen=size.CGSizeValue;CGRect island=TTIslandRect(screen,screen,UIEdgeInsetsMake(59,0,34,0));
        Check(!CGRectIsEmpty(island)&&fabs(CGRectGetMidX(island)-screen.width/2)<.1&&CGRectGetMaxY(island)<59,@"69 supported Island centered below screen top");
        Check(CGRectIsEmpty(TTIslandRect(CGSizeMake(screen.height,screen.width),CGSizeMake(screen.height,screen.width),UIEdgeInsetsMake(0,59,21,59))),@"69 rotation conservatively skips top-center Island");
    }
    for(NSValue *size in @[[NSValue valueWithCGSize:CGSizeMake(390,844)],[NSValue valueWithCGSize:CGSizeMake(428,926)],[NSValue valueWithCGSize:CGSizeMake(375,812)],[NSValue valueWithCGSize:CGSizeMake(768,1024)]]){
        Check(CGRectIsEmpty(TTIslandRect(size.CGSizeValue,size.CGSizeValue,UIEdgeInsetsMake(47,0,34,0))),@"69 ordinary notch and tablet never treated as Island");
    }
    Check(CGRectIsEmpty(TTIslandRect(CGSizeMake(393,852),CGSizeMake(393,852),UIEdgeInsetsMake(47,0,34,0))),@"69 screen dimensions alone cannot enable Island");
    Check(CGRectIsEmpty(TTIslandRect(CGSizeMake(393,852),CGSizeMake(350,700),UIEdgeInsetsMake(59,0,34,0))),@"69 nonfullscreen host cannot enable Island");
    [self.window layoutIfNeeded];[vc.view layoutIfNeeded];
    TTJokerPet *roamer=[TTJokerPet new];
    [D() setBool:YES forKey:@"tt.pet.enabled"];
    [roamer attach:vc];[roamer.link setPaused:YES];
    UIView *column=[[UIView alloc] initWithFrame:CGRectMake(self.window.bounds.size.width-80,180,64,420)];
    [self.window addSubview:column];
    NSMutableArray<UIButton *> *buttons=[NSMutableArray new];
    NSUInteger originalGestures=0;
    NSArray *roles=@[@"avatar",@"like",@"comment",@"bookmark",@"share"];
    for(NSUInteger i=0;i<roles.count;i++){
        UIButton *button=[UIButton buttonWithType:UIButtonTypeCustom];
        button.accessibilityIdentifier=roles[i];button.frame=CGRectMake(8,i*76,48,48);
        [button setImage:[UIImage systemImageNamed:@"star.fill"] forState:UIControlStateNormal];
        [column addSubview:button];[buttons addObject:button];
        originalGestures+=button.gestureRecognizers.count;
    }
    [self.window bringSubviewToFront:roamer.sprite];
    NSArray *frames=[buttons valueForKey:@"frame"];
    Check(roamer.host==self.window && [roamer playAreaVisible],@"68 attached visible window is a valid play area");
    vc.view.hidden=YES;
    Check(![roamer playAreaVisible],@"68 hidden feed pauses play area");
    vc.view.hidden=NO;
    UIView *attachedFeed=roamer.feedRoot;
    UIView *detachedFeed=[UIView new];roamer.feedRoot=detachedFeed;
    Check(![roamer playAreaVisible],@"68 detached feed never activates play area");
    roamer.feedRoot=nil;
    Check(![roamer playAreaVisible],@"68 released feed never activates play area");
    roamer.feedRoot=attachedFeed;
    [roamer scanSurfaces];
    NSLog(@"68 discovery count=%lu host=%@ hostWindow=%@ feed=%@ visible=%d top=%g floor=%g",(unsigned long)roamer.weakSurfaces.count,roamer.host,roamer.host.window,roamer.feedRoot,[roamer playAreaVisible],[roamer topY],[roamer floorY]);
    for(UIButton *button in buttons)NSLog(@"68 role=%@ rect=%@ accepted=%d",button.accessibilityIdentifier,NSStringFromCGRect([button convertRect:button.bounds toView:self.window]),[roamer surfaceRect:button result:NULL]);
    Check(roamer.weakSurfaces.count==5,@"68 all five native action roles discovered");
    Check(!roamer.sprite.userInteractionEnabled && ![roamer.sprite pointInside:CGPointMake(22,22) withEvent:nil],@"68 mascot decoration always passes touches through");
    // Even when drawn directly over an icon, hit testing belongs to the real button.
    for(UIButton *button in buttons){
        CGPoint point=[button convertPoint:CGPointMake(24,24) toView:self.window];roamer.sprite.center=point;
        UIView *hit=[self.window hitTest:point withEvent:nil];
        Check(hit==button || [hit isDescendantOfView:button],@"68 avatar/like/comment/save/share native hit tests survive mascot overlap");
    }
    roamer.sprite.center=CGPointMake(100,[roamer floorY]);roamer.nextScan=roamer.time+100;
    [roamer hopToSurface:buttons.lastObject];
    for(int i=0;i<26;i++)[roamer advance:.033];
    CGRect r=[buttons.lastObject convertRect:buttons.lastObject.bounds toView:self.window];
    Check(roamer.roamPerched && fabs(roamer.sprite.center.y-(r.origin.y-roamer.sprite.bounds.size.height/2))<.1,@"68 hop lands feet exactly on real share geometry");
    column.frame=CGRectOffset(column.frame,-9,-15);
    [roamer advance:.033];r=[buttons.lastObject convertRect:buttons.lastObject.bounds toView:self.window];
    Check(fabs(roamer.sprite.center.x-CGRectGetMidX(r))<.1&&fabs(roamer.sprite.center.y-(r.origin.y-roamer.sprite.bounds.size.height/2))<.1,@"68 perch tracks native scroll/layout movement");
    column.semanticContentAttribute=UISemanticContentAttributeForceRightToLeft;
    column.frame=CGRectMake(12,180,64,420);roamer.roamLastRect=CGRectZero;
    [roamer scanSurfaces];Check(roamer.weakSurfaces.count==5,@"68 same actions discovered on RTL physical left");
    [roamer advance:.033];r=[buttons.lastObject convertRect:buttons.lastObject.bounds toView:self.window];
    Check(fabs(roamer.sprite.center.x-CGRectGetMidX(r))<.1,@"68 RTL follows physical converted native position");
    NSMutableSet *visited=[NSMutableSet new];BOOL returned=NO,islandVisited=NO;
    for(int i=0;i<650;i++){
        if(roamer.roamPerched){
            if(roamer.roamIsland){
                islandVisited=YES;CGRect island=[roamer islandRect];
                Check(fabs(roamer.sprite.center.x-CGRectGetMidX(island))<.1 && fabs(roamer.sprite.center.y-CGRectGetMaxY(island)-roamer.sprite.bounds.size.height/2)<.1,@"69 mascot hangs beneath Island without covering pill");
                Check([roamer.behavior isEqual:@"dangle"] && !roamer.sprite.userInteractionEnabled,@"69 Island hanging remains passive");
            }else [visited addObject:roamer.roamTarget.accessibilityIdentifier];
            roamer.roamWait=0;
        }
        [roamer advance:.033];
        if(!roamer.roamPerched&&!roamer.roamHopping&&roamer.nextRoam>roamer.time){returned=YES;break;}
    }
    Check(islandVisited==!CGRectIsEmpty([roamer islandRect]),@"69 Island visit only on supported geometry");
    Check(visited.count==5 && returned,@"68 hops between all five real buttons then returns to tab-bar floor");
    Check(fabs(roamer.sprite.center.y-[roamer floorY])<.1,@"68 return lands at exact current tab-bar support");
    [roamer hopToSurface:buttons[2]];
    buttons[2].hidden=YES;[roamer advance:.033];
    Check(!roamer.roamHopping&&!roamer.roamPerched&&roamer.returningToFloor,@"68 hidden/recycled action cancels hop immediately");
    Check([roamer.behavior isEqual:@"fall"],@"68 cancellation fall is not overwritten in the same frame");
    [roamer advance:.033];
    Check(!roamer.roamHopping&&!roamer.roamPerched&&fabs(roamer.sprite.center.y-[roamer floorY])<.1,@"68 cancelled floor hop settles on the following physics frame");
    roamer.sprite.center=CGPointMake(100,[roamer floorY]-150);
    buttons[2].hidden=NO;[roamer hopToSurface:buttons[2]];
    column.hidden=YES;[roamer advance:.033];
    Check(roamer.returningToFloor,@"68 hidden ancestor invalidates its action surfaces");column.hidden=NO;
    UIScrollView *clip=[[UIScrollView alloc] initWithFrame:CGRectMake(0,0,100,100)];clip.clipsToBounds=YES;
    [self.window addSubview:clip];[column removeFromSuperview];[clip addSubview:column];
    [roamer scanSurfaces];Check(!roamer.weakSurfaces.count,@"68 offscreen clipped feed controls never become perches");
    [column removeFromSuperview];[self.window addSubview:column];[clip removeFromSuperview];
    [roamer scanSurfaces];[roamer hopToSurface:buttons[2]];
    [column removeFromSuperview];[roamer advance:.033];
    Check(!roamer.roamHopping&&roamer.returningToFloor,@"68 detached next-video surfaces release weak target");
    Check([[buttons valueForKey:@"frame"] isEqual:frames],@"68 all native action frames unchanged");
    NSUInteger finalGestures=0;for(UIButton *button in buttons)finalGestures+=button.gestureRecognizers.count;
    Check(finalGestures==originalGestures,@"68 no gestures added to native controls");
    [roamer refresh];
    // Simulator launch may still be inactive, so refresh can correctly leave link nil.
    // Supply an unscheduled link to exercise pause independently of launch activation.
    if(!roamer.link)roamer.link=[CADisplayLink displayLinkWithTarget:roamer selector:@selector(step:)];
    roamer.link.paused=NO;
    CGFloat before=roamer.time;CGFloat scanBefore=roamer.nextScan;CGPoint centerBefore=roamer.sprite.center;
    [roamer pause];[roamer step:roamer.link];
    Check(roamer.nextScan==scanBefore&&CGPointEqualToPoint(roamer.sprite.center,centerBefore),@"68 paused display callback cannot scan or move");
    Check(roamer.link.paused&&roamer.sprite.hidden&&roamer.time==before,@"68 background pause stops motion and discovery");
    [roamer.link invalidate];[roamer.sprite removeFromSuperview];
    NSLog(@"PASS 68 roaming all five actions, live geometry, RTL, touch passthrough, recycling, clipping, bar return and paused animation");
}
