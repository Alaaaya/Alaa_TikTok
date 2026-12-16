#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <dlfcn.h>

@interface TTKTabBar : UIView @end
@implementation TTKTabBar @end
@interface TTKTabBarButton : UIControl @end
@implementation TTKTabBarButton @end
@interface AWETabBarPlusButton : UIControl @end
@implementation AWETabBarPlusButton @end
@interface TTKFeedInteractionRootView : UIView @end
@implementation TTKFeedInteractionRootView @end

@interface LaunchDelegate : UIResponder <UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@property(nonatomic) BOOL exercised;
@end
@implementation LaunchDelegate
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    fprintf(stderr,"STAGE application didFinishLaunching entered\n");fflush(stderr);
    self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    UIViewController *root=[UIViewController new];self.window.rootViewController=root;
    [self.window makeKeyAndVisible];
    return YES;
}
- (void)applicationDidBecomeActive:(UIApplication *)app {
    if(self.exercised)return;self.exercised=YES;
    fprintf(stderr,"STAGE application active, beginning lifecycle stress\n");fflush(stderr);
    UIViewController *root=self.window.rootViewController;
    TTKTabBar *bar=[[TTKTabBar alloc] initWithFrame:CGRectMake(0,650,390,84)];
    for(int i=0;i<5;i++){
        UIControl *button=i==2?[AWETabBarPlusButton new]:[TTKTabBarButton new];
        button.frame=CGRectMake(i*78,0,78,49);
        UILabel *label=[[UILabel alloc] initWithFrame:CGRectMake(0,24,78,20)];label.text=@"Home";
        [button addSubview:label];[bar addSubview:button];
    }
    [root.view addSubview:bar];
    TTKFeedInteractionRootView *caption=[[TTKFeedInteractionRootView alloc] initWithFrame:CGRectMake(0,0,390,600)];
    CAGradientLayer *gradient=[CAGradientLayer layer];gradient.frame=CGRectMake(0,400,390,200);
    gradient.colors=@[(__bridge id)UIColor.clearColor.CGColor,(__bridge id)UIColor.blackColor.CGColor];
    [caption.layer addSublayer:gradient];[root.view insertSubview:caption belowSubview:bar];
    for(int i=0;i<50;i++){
        UIView *view=[UIView new];view.alpha=.9;view.hidden=NO;view.userInteractionEnabled=YES;
        [root.view addSubview:view];view.layer.opacity=.8;
        UIImageView *image=[UIImageView new];image.image=[UIImage systemImageNamed:@"house"];[view addSubview:image];
        [view setNeedsLayout];[view layoutIfNeeded];
        [bar setNeedsLayout];[bar layoutIfNeeded];[caption setNeedsLayout];[caption layoutIfNeeded];
        [view removeFromSuperview];
    }
    fprintf(stderr,"STAGE repeated UIKit lifecycle completed\n");fflush(stderr);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,3*NSEC_PER_SEC),dispatch_get_main_queue(),^{
        fprintf(stderr,"PASS production dylib dlopen, native hooks, startup and repeated UIKit lifecycle\n");fflush(stderr);
        exit(0);
    });
}
@end
int main(int argc,char **argv){
    @autoreleasepool{
        fprintf(stderr,"STAGE executable main entered\n");fflush(stderr);
        [NSUserDefaults.standardUserDefaults setObject:@{@"kill_switches":@{@"all":@YES},@"version":@"bad"} forKey:@"alaa_tt_remote_config_v1"];
        NSString *path=[NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"LaunchTweak.dylib"];
        fprintf(stderr,"STAGE production dlopen beginning\n");fflush(stderr);
        if(!dlopen(path.fileSystemRepresentation,RTLD_NOW|RTLD_GLOBAL)){
            fprintf(stderr,"FAIL dlopen %s\n",dlerror());return 1;
        }
        fprintf(stderr,"STAGE production dlopen completed, UIApplicationMain beginning\n");fflush(stderr);
        return UIApplicationMain(argc,argv,nil,NSStringFromClass(LaunchDelegate.class));
    }
}
