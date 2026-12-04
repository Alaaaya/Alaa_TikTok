{
    NSDictionary *valid=@{@"version":@1,@"glass_enabled":@YES,@"style":@"glass",@"tint_color":@"#FFFFFF",@"opacity":@1,@"hide_caption_gradient":@YES,@"floating_capsule":@YES,@"hide_labels":@YES};
    Check(RC67Validate(valid)!=nil,@"67 valid schema");
    for(id invalid in @[@[],NSNull.null,@{},@{@"version":@1}])Check(RC67Validate(invalid)==nil,@"67 non-object/missing keys rejected");
    NSDictionary *bad=@{@"version":@[@YES,@0,@1.5,@"1"],@"glass_enabled":@[@1,@"true",NSNull.null],@"style":@[@"bad",@1],@"tint_color":@[@"red",@"#FFFFFG",@"#12345"],@"opacity":@[@YES,@(-.1),@1.01,@"1"],@"hide_caption_gradient":@[@0],@"floating_capsule":@[@"yes"],@"hide_labels":@[@1]};
    for(NSString *key in bad)for(id value in bad[key]){NSMutableDictionary *obj=[valid mutableCopy];obj[key]=value;Check(RC67Validate(obj)==nil,@"67 strict field validation");}
    NSMutableDictionary *extra=[valid mutableCopy];extra[@"url"]=@"https://example.org";Check(!RC67Validate(extra),@"67 unknown keys rejected");
    RC67Values=valid;
    NSString *key=@"alaa_tt_remote_test_only";
    [D() removeObjectForKey:key];Check([RC67Value(key,@"glass_enabled") boolValue],@"67 remote default applies");
    [D() setBool:NO forKey:key];Check(![RC67Value(key,@"glass_enabled") boolValue],@"67 explicit false local wins");
    [D() removeObjectForKey:key];
    [D() setObject:valid forKey:RC67Cache];RC67Values=nil;Check(RC67Read().count==8,@"67 cached valid config");
    [D() setObject:@{@"version":@1} forKey:RC67Cache];RC67Values=nil;Check(RC67Read().count==0,@"67 corrupt cache fail open");
    [D() removeObjectForKey:RC67Cache];RC67Values=@{};
}
