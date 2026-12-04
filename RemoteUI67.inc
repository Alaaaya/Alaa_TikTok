// Only compact feed-header leaves, never a root/video or a whole header ancestor.
static NSMapTable<UIView *,NSNumber *> *RC67TopViews(void) {
    static NSMapTable *m;static dispatch_once_t once;
    dispatch_once(&once,^{m=[NSMapTable weakToStrongObjectsMapTable];});return m;
}
static void RC67Extras(void) {
    for(UIView *v in RC67TopViews().keyEnumerator.allObjects)v.hidden=[[RC67TopViews() objectForKey:v] boolValue];
    [RC67TopViews() removeAllObjects];
    NSDictionary *r=RC67Read();
    UIWindow *window=nil;
    for(UIWindow *w in UIApplication.sharedApplication.windows)if(w.isKeyWindow && !w.hidden && w.windowLevel==UIWindowLevelNormal){window=w;break;}
    if(!window || !RC67HookAllowed(@"UIView"))return;
    if([r[@"hide_top_shop"] boolValue]||[r[@"hide_top_live"] boolValue]) {
        NSMutableArray *queue=[NSMutableArray arrayWithObject:window],*candidates=[NSMutableArray array];
        NSUInteger recognized=0;
        for(NSUInteger i=0;i<queue.count&&i<1800;i++) {
            UIView *v=queue[i];
            NSString *name=NSStringFromClass(v.class).lowercaseString;
            if([name hasPrefix:@"ttjoker"]||[name hasPrefix:@"tt122"]||[name containsString:@"keyboard"])continue;
            CGRect rect=[v convertRect:v.bounds toView:window];
            if(rect.origin.y>=0&&rect.origin.y<window.safeAreaInsets.top+120&&rect.size.height>0&&rect.size.height<=80&&rect.size.width<window.bounds.size.width*.5) {
                NSString *text=[v isKindOfClass:UILabel.class]?((UILabel *)v).text:([v isKindOfClass:UIButton.class]?[(UIButton *)v currentTitle]:nil);
                if([@[@"For You",@"Following",@"Shop",@"LIVE",@"لك",@"أتابع",@"التسوق",@"مباشر"] containsObject:text])recognized++;
                BOOL shop=[@[@"Shop",@"التسوق"] containsObject:text];
                BOOL live=[@[@"LIVE",@"مباشر"] containsObject:text]||([name containsString:@"live"]&&([name containsString:@"entrance"]||[name containsString:@"button"]));
                if(([r[@"hide_top_shop"] boolValue]&&shop)||([r[@"hide_top_live"] boolValue]&&live))[candidates addObject:v];
            }
            if(queue.count<2200)[queue addObjectsFromArray:v.subviews];
        }
        if(recognized>=2)for(UIView *v in candidates){[RC67TopViews() setObject:@(v.hidden) forKey:v];v.hidden=YES;}
    }
    NSString *version=r[@"latest_dylib_version"],*message=r[@"notice_message"];
    BOOL newer=version.length&&[version compare:RC67DylibVersion options:NSNumericSearch]==NSOrderedDescending;
    if(!newer&&!message.length)return;
    NSString *identity=[NSString stringWithFormat:@"%@|%@",version?:@"",message?:@""];
    if([[D() stringForKey:@"alaa_tt_remote_notice_seen"] isEqual:identity])return;
    [D() setObject:identity forKey:@"alaa_tt_remote_notice_seen"];
    UILabel *label=[UILabel new];label.numberOfLines=0;label.textAlignment=NSTextAlignmentRight;
    label.font=[UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];
    label.textColor=UIColor.whiteColor;label.backgroundColor=[UIColor colorWithWhite:.08 alpha:.95];
    label.layer.cornerRadius=14;label.clipsToBounds=YES;label.userInteractionEnabled=NO;
    NSString *update=newer?[NSString stringWithFormat:@"تحديث جديد للإضافة متوفر (%@).",version]:@"";
    label.text=[NSString stringWithFormat:@"  %@%@%@  ",update,(update.length&&message.length)?@"\n":@"",message?:@""];
    label.frame=CGRectMake(16,window.safeAreaInsets.top+8,window.bounds.size.width-32,MIN(150,MAX(54,[label sizeThatFits:CGSizeMake(window.bounds.size.width-50,150)].height+24)));
    label.accessibilityLabel=label.text;[window addSubview:label];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(7*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        [UIView animateWithDuration:.25 animations:^{label.alpha=0;} completion:^(__unused BOOL done){[label removeFromSuperview];}];
    });
}
