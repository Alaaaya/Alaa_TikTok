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
    // Control application state explicitly, never rely on simulator launch timing.
    Method stateMethod=class_getInstanceMethod(UIApplication.class,@selector(applicationState));
    IMP originalState=method_getImplementation(stateMethod);
    IMP activeState=imp_implementationWithBlock(^UIApplicationState(id app){return UIApplicationStateActive;});
    method_setImplementation(stateMethod,activeState);
    TTJokerPet *roamer=[TTJokerPet new];
    [D() setBool:YES forKey:@"tt.pet.enabled"];
    [roamer attach:vc];[roamer.link setPaused:YES];roamer.nextFree=100000;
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
    Check([roamer playAreaVisible] && !roamer.sprite.hidden,@"70 hidden old feed cannot hide persistent window mascot");
    vc.view.hidden=NO;
    UIView *attachedFeed=roamer.feedRoot;
    UIView *detachedFeed=[UIView new];roamer.feedRoot=detachedFeed;
    Check([roamer playAreaVisible] && !roamer.sprite.hidden,@"70 detached old feed preserves visible window play area");
    roamer.feedRoot=nil;
    Check([roamer playAreaVisible] && !roamer.sprite.hidden,@"70 released old feed preserves visible window play area");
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
    // Actual root detach while PERCHED, not merely while travelling.
    UIViewController *oldVideo=[UIViewController new];oldVideo.view.frame=self.window.bounds;
    [self.window addSubview:oldVideo.view];[oldVideo.view addSubview:column];
    [roamer attach:oldVideo];[roamer.link setPaused:YES];[roamer scanSurfaces];
    [roamer hopToSurface:buttons[2]];
    for(int i=0;i<26;i++)[roamer advance:.033];
    Check(roamer.roamPerched && roamer.roamTarget==buttons[2],@"70 swipe fixture starts sitting on old video button");
    CGPoint beforeDetach=roamer.sprite.center;
    [oldVideo.view removeFromSuperview];
    [roamer.link setPaused:NO];[roamer step:roamer.link];
    Check(!roamer.roamHopping && !roamer.roamPerched && roamer.returningToFloor,@"70 swipe cancels detached perch in same animation frame");
    Check(!roamer.sprite.hidden && !roamer.link.paused && roamer.sprite.superview==self.window,@"70 detached video cannot hide or pause mascot");
    Check(hypot(roamer.sprite.center.x-beforeDetach.x,roamer.sprite.center.y-beforeDetach.y)<5,@"70 detach cancellation is continuous rather than teleporting offscreen");
    UIViewController *newVideo=[UIViewController new];newVideo.view.frame=self.window.bounds;
    [self.window addSubview:newVideo.view];[newVideo.view addSubview:column];[roamer attach:newVideo];
    Check(roamer.feedRoot==newVideo.view && roamer.sprite.superview==self.window && !roamer.sprite.hidden,@"70 replacement root reattaches visible mascot on persistent window");
    [roamer scanSurfaces];Check(roamer.weakSurfaces.count==5,@"70 next video supplies all new native targets");
    [roamer hopToSurface:buttons[1]];
    for(int i=0;i<26;i++)[roamer advance:.033];
    Check(roamer.roamPerched,@"70 mascot can land on replacement video's buttons");
    // Recover a removed decoration and a replaced UIWindow using the same scene.
    [roamer.sprite removeFromSuperview];[roamer ensureHost];
    Check(roamer.sprite.superview==self.window,@"70 removed decoration reattaches without feed lifecycle dependency");
    UIWindow *replacement=[[UIWindow alloc] initWithFrame:self.window.bounds];
    if(self.window.windowScene)replacement.windowScene=self.window.windowScene;
    replacement.rootViewController=[UIViewController new];replacement.hidden=NO;
    self.window.hidden=YES;[roamer ensureHost];
    Check(roamer.host==replacement && roamer.sprite.superview==replacement && !roamer.sprite.hidden,@"70 hidden old window rehosts continuous decoration");
    replacement.hidden=YES;self.window.hidden=NO;[roamer ensureHost];
    Check(roamer.host==self.window,@"70 recovery returns to current visible application window");
    [newVideo.view removeFromSuperview];[self.window addSubview:column];[roamer attach:vc];
    roamer.covered=YES;roamer.uiHidden=YES;[roamer refresh];
    Check(!roamer.sprite.hidden && !roamer.link.paused,@"70 settings or hidden feed chrome never suspend enabled mascot");
    roamer.covered=NO;roamer.uiHidden=NO;
    // Full-screen route must visit all horizontal thirds and vertical halves,
    // independently of tab bar, native buttons and Island availability.
    [roamer dropToFloor];roamer.returningToFloor=NO;roamer.randomSeed=529;
    NSMutableSet *thirds=[NSMutableSet new],*halves=[NSMutableSet new];
    for(int route=0;route<6;route++){
        [roamer wander];
        for(int frame=0;frame<75 && roamer.roamHopping;frame++){
            [roamer advance:.033];
            Check(CGRectContainsPoint([roamer freeArea],roamer.sprite.center),@"70 every roaming animation frame stays within screen safe bounds");
            Check(!roamer.sprite.hidden && !roamer.sprite.userInteractionEnabled,@"70 free roaming always visible and passive");
        }
        Check(roamer.roamFree && roamer.roamPerched,@"70 independent screen waypoint reached");
        CGRect area=[roamer freeArea];CGPoint point=roamer.sprite.center;
        [thirds addObject:@((NSInteger)((point.x-area.origin.x)/area.size.width*3))];
        [halves addObject:@((NSInteger)((point.y-area.origin.y)/area.size.height*2))];
        CGPoint hitPoint=[buttons[0] convertPoint:CGPointMake(24,24) toView:self.window];
        roamer.sprite.center=hitPoint;
        Check([self.window hitTest:hitPoint withEvent:nil]==buttons[0],@"70 fullscreen decoration cannot steal real native touches");
    }
    Check(thirds.count==3 && halves.count==2,@"70 autonomous route reaches whole screen beyond fixed targets");
    // Exercise natural scheduler, not just direct waypoint entry.
    [roamer dropToFloor];roamer.returningToFloor=NO;roamer.nextFree=roamer.time;
    [roamer advance:.033];Check(roamer.roamFree && roamer.roamHopping,@"70 display-link scheduler autonomously starts independent roaming");

    TTJokerPet *brain=[TTJokerPet new],*twin=[TTJokerPet new];
    brain.host=self.window;twin.host=self.window;brain.randomSeed=twin.randomSeed=9981;
    NSMutableSet *states=[NSMutableSet new],*durations=[NSMutableSet new],*moods=[NSMutableSet new];
    NSUInteger sleepyLie=0,energeticLie=0,energeticRun=0,sleepyRun=0;
    for(NSString *mood in @[@"curious",@"playful",@"energetic",@"sleepy"]){
        brain.mood=twin.mood=mood;brain.brainNextMood=twin.brainNextMood=100000;
        for(int decision=0;decision<300;decision++){
            NSString *prior=brain.behavior;
            [brain chooseFloor];[twin chooseFloor];
            Check([brain.behavior isEqual:twin.behavior] && brain.remaining==twin.remaining,@"71 fixed seed exactly reproduces brain choices and durations");
            Check(![brain.behavior isEqual:prior],@"71 immediate action repetition suppressed");
            Check(brain.remaining>=.24 && brain.remaining<7,@"71 varied action timing remains bounded");
            [states addObject:brain.behavior];[durations addObject:@(brain.remaining)];
            if([mood isEqual:@"sleepy"]){sleepyLie+=[brain.behavior isEqual:@"lie"];sleepyRun+=[brain.behavior isEqual:@"run"];}
            if([mood isEqual:@"energetic"]){energeticLie+=[brain.behavior isEqual:@"lie"];energeticRun+=[brain.behavior isEqual:@"run"];}
        }
    }
    Check(states.count==14 && durations.count>100,@"71 all weighted behaviors and varied timings reachable");
    Check(sleepyLie>energeticLie && energeticRun>sleepyRun,@"71 moods measurably bias sleeping and running weights");
    for(int decision=0;decision<100;decision++){
        brain.time+=25;brain.brainNextMood=0;[brain chooseFloor];[moods addObject:brain.mood];
    }
    Check(moods.count==4,@"71 autonomous mood changes cover every temperament");
    [roamer dropToFloor];roamer.returningToFloor=NO;roamer.nextFree=roamer.time+100;
    roamer.sprite.center=CGPointMake(120,[roamer floorY]);[roamer begin:@"lie" duration:5];
    [roamer advance:.033];
    Check([roamer.behavior isEqual:@"lie"] && !roamer.sprite.hidden && !roamer.link.paused,@"71 sleeping keeps character visible and display link alive");
    roamer.lastLike=-10;[roamer react:@"like"];
    Check([roamer.mood isEqual:@"playful"] && [roamer.behavior isEqual:@"bounce"],@"71 native like event produces visible playful reaction");
    CGFloat likeTime=roamer.lastLike;[roamer react:@"like"];
    Check(roamer.lastLike==likeTime,@"71 duplicated native like observation coalesces");
    roamer.lastSwipe=-10;[roamer hopToSurface:buttons[0]];[roamer react:@"swipe"];
    Check([roamer.mood isEqual:@"curious"] && roamer.returningToFloor && !roamer.roamHopping && !roamer.sprite.hidden,@"71 swipe reacts curiously and cancels stale target without disappearing");
    [D() setBool:NO forKey:@"tt.pet.enabled"];[roamer step:roamer.link];
    Check(roamer.sprite.hidden && roamer.link.paused,@"71 explicit user off pauses visible-only engine");
    [D() setBool:YES forKey:@"tt.pet.enabled"];[roamer refresh];
    IMP backgroundState=imp_implementationWithBlock(^UIApplicationState(id app){return UIApplicationStateBackground;});
    method_setImplementation(stateMethod,backgroundState);
    CGFloat before=roamer.time;CGFloat scanBefore=roamer.nextScan;CGPoint centerBefore=roamer.sprite.center;
    [roamer step:roamer.link];
    Check(roamer.nextScan==scanBefore&&CGPointEqualToPoint(roamer.sprite.center,centerBefore),@"68 background display callback cannot scan or move");
    Check(roamer.link.paused&&roamer.sprite.hidden&&roamer.time==before,@"68 background pause stops motion and discovery");
    method_setImplementation(stateMethod,activeState);[roamer refresh];
    Check(!roamer.sprite.hidden && !roamer.link.paused,@"70 foreground restores continuous visible engine");
    method_setImplementation(stateMethod,originalState);imp_removeBlock(activeState);imp_removeBlock(backgroundState);
    [roamer.link invalidate];[roamer.sprite removeFromSuperview];[column removeFromSuperview];
    NSLog(@"PASS 70 persistent swipe/root/window recovery, safe fullscreen routes and passthrough");
    NSLog(@"PASS 71 weighted seeded brain, moods, duration variety, visible sleep, native events");
    NSLog(@"PASS 68 roaming all five actions, live geometry, RTL, touch passthrough, recycling, clipping, bar return and paused animation");
}
