// Additive settings header. Existing TikDog cells, delegates and navigation stay owned by TikDog.
static const void *RR69SettingsKey=&RR69SettingsKey;
static void JKInstaApplyAll(void);
static void JKInstaEnsureTimer(void);
@interface RR69SettingsHeader:UIView
@property(nonatomic,strong) UISwitch *toggle;
@property(nonatomic,strong) UILabel *titleLabel,*noteLabel;
@property(nonatomic,strong) UIView *originalHeader;
@end
@implementation RR69SettingsHeader
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.accessibilityIdentifier=@"reference69.tikdog.settings";
        self.toggle=[UISwitch new];self.toggle.accessibilityLabel=@"Instagram-style bar and rail";self.toggle.accessibilityIdentifier=@"reference69.enabled";
        [self.toggle addTarget:self action:@selector(changed:) forControlEvents:UIControlEventValueChanged];[self addSubview:self.toggle];
        self.titleLabel=[UILabel new];self.titleLabel.text=@"Instagram-style bar and rail";self.titleLabel.textColor=UIColor.labelColor;self.titleLabel.font=[UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];self.titleLabel.numberOfLines=2;[self addSubview:self.titleLabel];
        self.noteLabel=[UILabel new];self.noteLabel.text=@"Changes apply when you return to the feed. TikDog stays enabled.";self.noteLabel.textColor=UIColor.secondaryLabelColor;self.noteLabel.font=[UIFont systemFontOfSize:12];self.noteLabel.numberOfLines=2;[self addSubview:self.noteLabel];
    }return self;
}
- (void)changed:(UISwitch *)sender{
    [NSUserDefaults.standardUserDefaults setBool:sender.on forKey:@"tt.reference69.enabled"];
    JKInstaApplyAll();if(sender.on)JKInstaEnsureTimer();
}
- (void)layoutSubviews{
    [super layoutSubviews];CGFloat width=self.bounds.size.width;
    self.toggle.frame=CGRectMake(MAX(16,width-68),18,51,31);
    self.titleLabel.frame=CGRectMake(16,10,MAX(80,width-100),44);
    self.noteLabel.frame=CGRectMake(16,57,MAX(80,width-32),34);
    if(self.originalHeader){CGRect f=self.originalHeader.frame;f.origin=CGPointMake(0,100);f.size.width=width;self.originalHeader.frame=f;}
}
@end
static void RR69SettingsAttach(UIViewController *controller){
    id candidate=JKObject(controller,@"tableView");
    if(![candidate isKindOfClass:UITableView.class])return;
    UITableView *table=candidate;RR69SettingsHeader *header=objc_getAssociatedObject(table,RR69SettingsKey);
    if(!header){
        UIView *original=table.tableHeaderView;
        header=[[RR69SettingsHeader alloc] initWithFrame:CGRectMake(0,0,table.bounds.size.width,100+(original?original.bounds.size.height:0))];
        header.originalHeader=original;if(original)[header addSubview:original];
        objc_setAssociatedObject(table,RR69SettingsKey,header,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        table.tableHeaderView=header;
    }
    header.toggle.on=RR69Enabled();[header setNeedsLayout];
}
