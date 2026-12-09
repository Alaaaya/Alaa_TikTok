// Remote configuration is disabled in release builds after a launch regression.
// Keep local appearance features; never touch cached remote data from native hooks.
#ifndef RC67_REMOTE_ENABLED
#define RC67_REMOTE_ENABLED 0
#endif
static void TTGRefreshAll(void);
static void JKStyleApplyAll(void);
static NSDictionary *RC67Values;
static void RC67Extras(void);
static NSString *const RC67DylibVersion=@"67.0.0";
static NSString *const RC67Cache=@"alaa_tt_remote_config_v1";
static NSDictionary *RC67Validate(id obj) {
    if(![obj isKindOfClass:NSDictionary.class])return nil;
    NSSet *keys=[NSSet setWithArray:@[@"version",@"glass_enabled",@"style",@"tint_color",@"opacity",@"hide_caption_gradient",@"floating_capsule",@"hide_labels"]];
    NSSet *optional=[NSSet setWithArray:@[@"hide_top_shop",@"hide_top_live",@"capsule_height",@"capsule_inset",@"corner_radius",@"kill_switches",@"notice_message",@"latest_dylib_version"]];
    NSMutableSet *all=[keys mutableCopy];[all unionSet:optional];
    if(![keys isSubsetOfSet:[NSSet setWithArray:[obj allKeys]]])return nil;
    for(id key in [obj allKeys])if(![all containsObject:key])return nil;
    for(NSString *k in @[@"hide_top_shop",@"hide_top_live"])if(obj[k]&&CFGetTypeID((__bridge CFTypeRef)obj[k])!=CFBooleanGetTypeID())return nil;
    NSDictionary *ranges=@{@"capsule_height":@[@44,@80],@"capsule_inset":@[@0,@40],@"corner_radius":@[@0,@40]};
    for(NSString *k in ranges)if(obj[k]){id n=obj[k];if(![n isKindOfClass:NSNumber.class]||CFGetTypeID((__bridge CFTypeRef)n)==CFBooleanGetTypeID()||!isfinite([n doubleValue])||[n doubleValue]<[ranges[k][0] doubleValue]||[n doubleValue]>[ranges[k][1] doubleValue])return nil;}
    if(obj[@"notice_message"]&&(![obj[@"notice_message"] isKindOfClass:NSString.class]||[obj[@"notice_message"] length]>200||[obj[@"notice_message"] rangeOfCharacterFromSet:NSCharacterSet.controlCharacterSet].location!=NSNotFound))return nil;
    if(obj[@"latest_dylib_version"]){id v=obj[@"latest_dylib_version"];if(![v isKindOfClass:NSString.class]||[v length]>20||[v rangeOfString:@"^[0-9]{1,5}(\\.[0-9]{1,5}){0,2}$" options:NSRegularExpressionSearch].location==NSNotFound)return nil;}
    if(obj[@"kill_switches"]){
        if(![obj[@"kill_switches"] isKindOfClass:NSDictionary.class])return nil;
        NSSet *allowed=[NSSet setWithArray:@[@"all",@"AWEAwemeModel",@"AWEFeedCellViewController",@"AWEFeedSlidingScrollView",@"AWEFeedVideoButton",@"AWEFeedViewTemplateCell",@"AWENewFeedTableView",@"AWENormalModeTabBarController",@"AWEPlayInteractionWarningElementView",@"AWEPlayVideoPlayerController",@"AWEPlayVideoPlayerControllerBackgroundView",@"AWEProfileImagePreviewView",@"AWETextInputController",@"CALayer",@"MTKView",@"TIKTOKProfileHeaderView",@"TTKFeedInteractionBackgroundView",@"TTKFeedInteractionMainView",@"TTKFeedInteractionRootView",@"TTKFeedPlayerContainerView",@"TTKMediaBusinessCoverImageView",@"TTKStoryDetailTableViewCell",@"TTKTabBar",@"TTMetalView",@"TTPlayerView",@"UIButton",@"UICollectionViewCell",@"UIImageView",@"UIScrollView",@"UITabBar",@"UITableViewCell",@"UIView",@"UIViewController",@"UIWindow"]];
        for(id k in obj[@"kill_switches"])if(![allowed containsObject:k]||CFGetTypeID((__bridge CFTypeRef)obj[@"kill_switches"][k])!=CFBooleanGetTypeID())return nil;
    }
    id version=obj[@"version"];
    if(![version isKindOfClass:NSNumber.class]||CFGetTypeID((__bridge CFTypeRef)version)==CFBooleanGetTypeID()||[version doubleValue]!=floor([version doubleValue])||[version doubleValue]<1||[version doubleValue]>2147483647)return nil;
    for(NSString *k in @[@"glass_enabled",@"hide_caption_gradient",@"floating_capsule",@"hide_labels"])
        if(CFGetTypeID((__bridge CFTypeRef)obj[k])!=CFBooleanGetTypeID())return nil;
    if(![@[@"glass",@"dark",@"light"] containsObject:obj[@"style"]])return nil;
    id tint=obj[@"tint_color"];
    if(![tint isKindOfClass:NSString.class]||[tint length]!=7||![tint hasPrefix:@"#"]||
       [[tint substringFromIndex:1] rangeOfCharacterFromSet:[[NSCharacterSet characterSetWithCharactersInString:@"0123456789abcdefABCDEF"] invertedSet]].location!=NSNotFound)return nil;
    id opacity=obj[@"opacity"];
    if(![opacity isKindOfClass:NSNumber.class]||CFGetTypeID((__bridge CFTypeRef)opacity)==CFBooleanGetTypeID()||!isfinite([opacity doubleValue])||[opacity doubleValue]<0||[opacity doubleValue]>1)return nil;
    return [obj copy];
}
static NSDictionary *RC67Read(void) {
#if !RC67_REMOTE_ENABLED
    return @{};
#else
    if(!RC67Values)RC67Values=RC67Validate([D() objectForKey:RC67Cache])?:@{};
    return RC67Values;
#endif
}
// Persistent values are explicit local choices, never register remote defaults
// into the user's preference keys. Existing choices survive the upgrade.
static id RC67Local(NSString *key) {
#if RC67_REMOTE_ENABLED
    NSString *bundle=NSBundle.mainBundle.bundleIdentifier;
    return bundle.length?[D() persistentDomainForName:bundle][key]:[D() objectForKey:key];
#else
    return [D() objectForKey:key];
#endif
}
static id RC67Value(NSString *local,NSString *remote) {
    return RC67Local(local)?:RC67Read()[remote];
}
static BOOL RC67HookAllowed(NSString *key) {
#if !RC67_REMOTE_ENABLED
    return YES;
#else
    NSDictionary *kills=RC67Read()[@"kill_switches"];
    return ![kills[@"all"] boolValue]&&![kills[key] boolValue];
#endif
}
static CGFloat RC67Number(NSString *key,CGFloat fallback) {
    id n=RC67Read()[key];return n?[n doubleValue]:fallback;
}
static void RC67Material(UIVisualEffectView *glass) {
    NSDictionary *r=RC67Read();
    glass.alpha=(r[@"opacity"]&&!RC67Local(@"tt61.glass"))?[r[@"opacity"] doubleValue]:1;
    if(r[@"tint_color"]&&!RC67Local(@"tt61.barColor")&&!RC67Local(@"tt61.glass")&&!UIAccessibilityIsReduceTransparencyEnabled()) {
        unsigned int rgb=0;[[NSScanner scannerWithString:[r[@"tint_color"] substringFromIndex:1]] scanHexInt:&rgb];
        glass.contentView.backgroundColor=[UIColor colorWithRed:((rgb>>16)&255)/255.0 green:((rgb>>8)&255)/255.0 blue:(rgb&255)/255.0 alpha:.18];
    }
}
#include "RemoteUI67.inc"
@interface RC67Fetch:NSObject<NSURLSessionDataDelegate>
@property(nonatomic,strong) NSMutableData *bytes;
@property(nonatomic,strong) NSURLSession *session;
@end
@implementation RC67Fetch
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task willPerformHTTPRedirection:(NSHTTPURLResponse *)response newRequest:(NSURLRequest *)request completionHandler:(void (^)(NSURLRequest *))completionHandler {
    // Never follow redirects to another host, path, or insecure origin.
    completionHandler(nil);
}
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)task didReceiveResponse:(NSURLResponse *)response completionHandler:(void (^)(NSURLSessionResponseDisposition))completionHandler {
    BOOL ok=[response isKindOfClass:NSHTTPURLResponse.class]&&[(NSHTTPURLResponse *)response statusCode]==200&&response.expectedContentLength<=16384&&[response.MIMEType.lowercaseString isEqual:@"application/json"];
    completionHandler(ok?NSURLSessionResponseAllow:NSURLSessionResponseCancel);
}
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)task didReceiveData:(NSData *)data {
    if(data.length>16384-self.bytes.length){[task cancel];return;}
    [self.bytes appendData:data];
}
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task didCompleteWithError:(NSError *)error {
    NSDictionary *valid=error?nil:RC67Validate([NSJSONSerialization JSONObjectWithData:self.bytes options:0 error:nil]);
    if(valid)dispatch_async(dispatch_get_main_queue(),^{
        RC67Values=valid;[D() setObject:valid forKey:RC67Cache];TTGRefreshAll();JKStyleApplyAll();RC67Extras();
    });
    [session finishTasksAndInvalidate];self.session=nil;
}
@end
#if RC67_REMOTE_ENABLED && !defined(RC67_TEST)
__attribute__((constructor)) static void RC67Start(void) {
    @autoreleasepool {
        // No synchronous networking, waits, or UIKit work on the loader thread.
        dispatch_async(dispatch_get_main_queue(),^{
            RC67Read();
            [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *note){RC67Extras();}];
            RC67Extras();
            NSURLSessionConfiguration *cfg=NSURLSessionConfiguration.ephemeralSessionConfiguration;
            cfg.timeoutIntervalForRequest=4;cfg.timeoutIntervalForResource=6;
            cfg.HTTPCookieStorage=nil;cfg.HTTPShouldSetCookies=NO;cfg.URLCredentialStorage=nil;cfg.URLCache=nil;
            RC67Fetch *fetch=[RC67Fetch new];fetch.bytes=[NSMutableData data];
            fetch.session=[NSURLSession sessionWithConfiguration:cfg delegate:fetch delegateQueue:nil];
            NSURL *url=[NSURL URLWithString:@"https://mirsa-app.mooo.com/tweaks/tiktok/config.json"];
            [[fetch.session dataTaskWithURL:url] resume];
        });
    }
}

#endif
