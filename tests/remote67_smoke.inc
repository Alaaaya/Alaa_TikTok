#if RC67_REMOTE_ENABLED
{
    NSDictionary *valid=@{@"version":@1,@"glass_enabled":@YES,@"style":@"glass",@"tint_color":@"#FFFFFF",@"opacity":@1,@"hide_caption_gradient":@YES,@"floating_capsule":@YES,@"hide_labels":@YES};
    Check(RC67Validate(valid)!=nil,@"67 valid schema");
    for(id invalid in @[@[],NSNull.null,@{},@{@"version":@1}])Check(RC67Validate(invalid)==nil,@"67 non-object/missing keys rejected");
    NSDictionary *bad=@{@"version":@[@YES,@0,@1.5,@"1"],@"glass_enabled":@[@1,@"true",NSNull.null],@"style":@[@"bad",@1],@"tint_color":@[@"red",@"#FFFFFG",@"#12345"],@"opacity":@[@YES,@(-.1),@1.01,@"1"],@"hide_caption_gradient":@[@0],@"floating_capsule":@[@"yes"],@"hide_labels":@[@1]};
    for(NSString *key in bad)for(id value in bad[key]){NSMutableDictionary *obj=[valid mutableCopy];obj[key]=value;Check(RC67Validate(obj)==nil,@"67 strict field validation");}
    NSMutableDictionary *extra=[valid mutableCopy];extra[@"url"]=@"https://example.org";Check(!RC67Validate(extra),@"67 unknown keys rejected");
    NSMutableDictionary *extended=[valid mutableCopy];
    [extended addEntriesFromDictionary:@{@"hide_top_shop":@YES,@"hide_top_live":@NO,@"capsule_height":@60,@"capsule_inset":@16,@"corner_radius":@20,@"kill_switches":@{@"all":@NO,@"TTKTabBar":@YES},@"notice_message":@"تحديث تجريبي",@"latest_dylib_version":@"68.0.1"}];
    Check(RC67Validate(extended)!=nil,@"67 valid extended config");
    RC67Values=extended;Check(!RC67HookAllowed(@"TTKTabBar")&&RC67HookAllowed(@"UIView"),@"67 per class safety bypass");
    extended[@"kill_switches"]=@{@"all":@YES};RC67Values=extended;Check(!RC67HookAllowed(@"UIView"),@"67 master safety bypass");
    for(NSString *k in @[@"capsule_height",@"capsule_inset",@"corner_radius"]){NSMutableDictionary *badSize=[valid mutableCopy];badSize[k]=@1000;Check(!RC67Validate(badSize),@"67 bounded geometry");}
    NSMutableDictionary *badKill=[valid mutableCopy];badKill[@"kill_switches"]=@{@"unknown":@YES};Check(!RC67Validate(badKill),@"67 unknown hook rejected");
    RC67Values=valid;
    NSString *key=@"alaa_tt_remote_test_only";
    [D() removeObjectForKey:key];Check([RC67Value(key,@"glass_enabled") boolValue],@"67 remote default applies");
    [D() setBool:NO forKey:key];Check(![RC67Value(key,@"glass_enabled") boolValue],@"67 explicit false local wins");
    [D() removeObjectForKey:key];
    [D() setObject:valid forKey:RC67Cache];RC67Values=nil;Check(RC67Read().count==8,@"67 cached valid config");
    [D() setObject:@{@"version":@1} forKey:RC67Cache];RC67Values=nil;Check(RC67Read().count==0,@"67 corrupt cache fail open");
    [D() removeObjectForKey:RC67Cache];RC67Values=@{};
}
#else
{
    // Even a previously cached global kill switch cannot affect release startup.
    [D() setObject:@{@"kill_switches":@{@"all":@YES},@"version":@"invalid"} forKey:RC67Cache];
    RC67Values=@{@"kill_switches":@{@"all":@YES}};
    Check(RC67Read().count==0,@"67 release ignores remote cache and in-memory values");
    Check(RC67HookAllowed(@"UIView")&&RC67HookAllowed(@"CALayer")&&RC67HookAllowed(@"TTKTabBar"),@"67 release hooks have no remote defaults dependency");
    Check(RC67Number(@"capsule_height",62)==62,@"67 release geometry keeps native fallback");
    NSString *key=@"alaa_tt_remote_test_only";
    [D() setBool:NO forKey:key];Check(![RC67Value(key,@"glass_enabled") boolValue],@"67 release local false preserved");
    [D() setBool:YES forKey:key];Check([RC67Value(key,@"glass_enabled") boolValue],@"67 release local true preserved");
    [D() removeObjectForKey:key];[D() removeObjectForKey:RC67Cache];RC67Values=nil;
    NSLog(@"PASS 67 production local-only startup and poisoned cache");
}
#endif
