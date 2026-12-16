// Reels v2 settings block. Used standalone in Joker's own settings page, and as an
// additive header if a third-party TikDog settings screen happens to be present.
// The whole block is forced left-to-right, also under an Arabic system language.
static const void *RR69SettingsKey=&RR69SettingsKey;
static const CGFloat RR69SettingsHeaderHeight=268;
static void JKInstaApplyAll(void);
static void JKInstaEnsureTimer(void);
@interface RR69SettingsHeader:UIView
@property(nonatomic,strong) UISwitch *toggle;
@property(nonatomic,strong) UILabel *titleLabel,*noteLabel,*scrollLabel,*backgroundLabel;
@property(nonatomic,strong) UISegmentedControl *scrollPicker,*backgroundPicker;
@property(nonatomic,strong) UIView *originalHeader;
- (void)syncFromDefaults;
@end
@implementation RR69SettingsHeader
- (UISemanticContentAttribute)semanticContentAttribute{return UISemanticContentAttributeForceLeftToRight;}
- (UIUserInterfaceLayoutDirection)effectiveUserInterfaceLayoutDirection{return UIUserInterfaceLayoutDirectionLeftToRight;}
- (UILabel *)label:(NSString *)text size:(CGFloat)size weight:(UIFontWeight)weight color:(UIColor *)color {
    UILabel *l=[UILabel new];l.text=text;l.textColor=color;l.font=[UIFont systemFontOfSize:size weight:weight];l.numberOfLines=2;
    l.textAlignment=NSTextAlignmentLeft;l.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;[self addSubview:l];return l;
}
- (UISegmentedControl *)picker:(NSArray *)items identifier:(NSString *)identifier label:(NSString *)label action:(SEL)action {
    UISegmentedControl *p=[[UISegmentedControl alloc] initWithItems:items];
    p.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;p.apportionsSegmentWidthsByContent=YES;
    p.accessibilityIdentifier=identifier;p.accessibilityLabel=label;
    [p setTitleTextAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:11.5 weight:UIFontWeightSemibold]} forState:UIControlStateNormal];
    [p addTarget:self action:action forControlEvents:UIControlEventValueChanged];[self addSubview:p];return p;
}
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.accessibilityIdentifier=@"reference69.tikdog.settings";
        [super setSemanticContentAttribute:UISemanticContentAttributeForceLeftToRight];
        self.toggle=[UISwitch new];self.toggle.semanticContentAttribute=UISemanticContentAttributeForceLeftToRight;
        self.toggle.accessibilityLabel=RR69Text(@"Instagram Reels bar and buttons",@"شريط وأزرار Instagram Reels");self.toggle.accessibilityIdentifier=@"reference69.enabled";
        [self.toggle addTarget:self action:@selector(changed:) forControlEvents:UIControlEventValueChanged];[self addSubview:self.toggle];
        self.titleLabel=[self label:self.toggle.accessibilityLabel size:16 weight:UIFontWeightSemibold color:UIColor.labelColor];
        self.noteLabel=[self label:RR69Text(@"Changes apply when you return to the feed.",@"التغييرات بتنطبق لما ترجع للخلاصة.") size:12 weight:UIFontWeightRegular color:UIColor.secondaryLabelColor];
        self.scrollLabel=[self label:RR69Text(@"Bar on scroll",@"الشريط عند التمرير") size:16 weight:UIFontWeightSemibold color:UIColor.labelColor];
        self.scrollPicker=[self picker:RR69ScrollTitles() identifier:@"reference69.scrollMode" label:self.scrollLabel.text action:@selector(scrollChanged:)];
        self.backgroundLabel=[self label:RR69Text(@"Bar background",@"خلفية الشريط") size:16 weight:UIFontWeightSemibold color:UIColor.labelColor];
        self.backgroundPicker=[self picker:RR69BackgroundTitles() identifier:@"reference69.barBackground" label:self.backgroundLabel.text action:@selector(backgroundChanged:)];
        [self syncFromDefaults];
    }return self;
}
- (void)syncFromDefaults {
    self.toggle.on=RR69Enabled();self.scrollPicker.selectedSegmentIndex=RR69Mode();self.backgroundPicker.selectedSegmentIndex=RR69Background();[self setNeedsLayout];
}
- (void)changed:(UISwitch *)sender{
    [NSUserDefaults.standardUserDefaults setBool:sender.on forKey:@"tt.reference69.enabled"];
    JKInstaApplyAll();if(sender.on)JKInstaEnsureTimer();
}
- (void)scrollChanged:(UISegmentedControl *)sender{
    NSInteger mode=sender.selectedSegmentIndex;if(mode<0||mode>=RR69ScrollModeCount)mode=RR69ScrollNone;
    [NSUserDefaults.standardUserDefaults setInteger:mode forKey:RR69ScrollModeKey];
    JKInstaApplyAll();
}
- (void)backgroundChanged:(UISegmentedControl *)sender{
    NSInteger bg=sender.selectedSegmentIndex;if(bg<0||bg>1)bg=RR69BackgroundGlass;
    [NSUserDefaults.standardUserDefaults setInteger:bg forKey:RR69BackgroundKey];
    JKInstaApplyAll();
}
- (void)layoutSubviews{
    [super layoutSubviews];CGFloat width=self.bounds.size.width,w=MAX(80,width-32);
    // Physical left-to-right placement.
    self.toggle.frame=CGRectMake(MAX(16,width-67),18,51,31);
    self.titleLabel.frame=CGRectMake(16,10,MAX(80,width-100),44);
    self.noteLabel.frame=CGRectMake(16,57,w,34);
    self.scrollLabel.frame=CGRectMake(16,100,w,25);
    self.scrollPicker.frame=CGRectMake(16,132,w,36);
    self.backgroundLabel.frame=CGRectMake(16,182,w,25);
    self.backgroundPicker.frame=CGRectMake(16,214,w,36);
    if(self.originalHeader){CGRect f=self.originalHeader.frame;f.origin=CGPointMake(0,RR69SettingsHeaderHeight);f.size.width=width;self.originalHeader.frame=f;}
}
@end
static void RR69SettingsAttach(UIViewController *controller){
    id candidate=JKObject(controller,@"tableView");
    if(![candidate isKindOfClass:UITableView.class])return;
    UITableView *table=candidate;RR69SettingsHeader *header=objc_getAssociatedObject(table,RR69SettingsKey);
    if(!header){
        UIView *original=table.tableHeaderView;
        header=[[RR69SettingsHeader alloc] initWithFrame:CGRectMake(0,0,table.bounds.size.width,RR69SettingsHeaderHeight+(original?original.bounds.size.height:0))];
        header.originalHeader=original;
        objc_setAssociatedObject(table,RR69SettingsKey,header,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        table.tableHeaderView=header;
        // UITableView detaches its previous header while replacing it.
        // Reparent only after replacement so the native header stays in our wrapper.
        if(original)[header addSubview:original];
    }
    [header syncFromDefaults];
}
