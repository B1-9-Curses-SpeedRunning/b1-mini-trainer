#include "lwindowapplication.h"
#include "lwindow.h"
#include "lwindowcontext.h"
#include "lstackedview.h"
#include "lflexlayout.h"
#include "lbutton.h"
#include "llabel.h"
#include "ltextfield.h"
#include "ldropdown.h"
#include "lactionitem.h"
#include "lcheckbox.h"
#include "labstractdrawcontext.h"
#include <windows.h>
#include <commctrl.h>
#include <cstdio>
static bool delivered=false;
LRESULT CALLBACK bridge(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR){
    if(msg==WM_HOTKEY && wp==101){delivered=true;return 0;}
    if(msg==WM_NCDESTROY)RemoveWindowSubclass(h,bridge,id);
    return DefSubclassProc(h,msg,wp,lp);
}


constexpr unsigned ink=0x222a43, muted=0x717998, purple=0x6552cf, lilac=0xe5e0fc, side=0xf3f2f9, edge=0xe5e5f0, paper=0xffffff, panel=0xf8f8fb;
using DC=LAbstractDrawContext;
LFont ui(int size,bool bold=false){return LFont(bold?"Microsoft YaHei:style=Bold":"Microsoft YaHei",size);}
void roundBox(DC* d,int x,int y,int w,int h,int r,unsigned c){
    d->setBrushColor(LColor(c));
    d->fillRect(x+r,y,w-2*r,h);
    d->fillRect(x,y+r,w,h-2*r);
    for(int cx:{x+r,x+w-r-1})for(int cy:{y+r,y+h-r-1})d->fillCircle(cx,cy,r);
}
void box(DC* d,int w,int h,unsigned bg,unsigned border){
    roundBox(d,0,0,w,h,9,border);roundBox(d,1,1,w-2,h-2,8,bg);
}
struct Shell:LComponent{
    using LComponent::LComponent;
    void paint(DC* d) override{
        LComponent::paint(d);
        roundBox(d,18,10,31,31,7,purple);
        d->setPenColor(LColor(paper));d->drawText(LRect(18,9,31,31),"风",ui(17,true));
        d->setBrushColor(LColor(edge));
        d->fillRect(0,52,width(),1);d->fillRect(0,763,width(),1);d->fillRect(198,53,1,710);
    }
};
struct Parameters:LComponent{
    using LComponent::LComponent;
    int rows=0;
    void paint(DC* d) override{
        LComponent::paint(d);
        d->setBrushColor(LColor(edge));
        for(int i=0;i<rows;i++)d->fillRect(25,70+63*i,699,1);
    }
};
struct Button:LButton{
    using LButton::LButton;
    bool nav=false,selected=false,primary=false,title=false,action=false;
    void paint(DC* d) override{
        LComponent::paint(d);
        unsigned fg=ink;
        if(nav){
            if(selected || isHovered())roundBox(d,0,0,width(),height(),10,selected?lilac:0xebe9f7);
            if(selected)fg=0x5342c6;
        }else if(primary){
            roundBox(d,0,0,width(),height(),10,isActivated()?0x4936aa:isHovered()?0x5947c3:purple);fg=paper;
        }else if(title){
            if(isHovered())roundBox(d,1,1,width()-2,height()-2,6,lilac);
            fg=muted;
        }else{
            box(d,width(),height(),isHovered()?lilac:action?panel:paper,isHovered()?purple:edge);
            if(!action)fg=muted;
        }
        d->setPenColor(LColor(fg));
        d->drawText(LRect(nav?11:0,0,width(),height()),text(),ui(primary?18:nav?16:13,primary||selected),nav?Lark::AlignLeft|Lark::AlignCenterV:Lark::AlignCenter);
    }
};
struct Switch:LCheckBox{
    using LCheckBox::LCheckBox;
    void paint(DC* d) override{
        LComponent::paint(d);
        bool on=checkState()==Checked;
        roundBox(d,0,0,43,25,12,on?purple:0xcbcade);
        d->setBrushColor(LColor(paper));d->fillCircle(on?30:12,12,8);
    }
};
struct Frame:LComponent{
    using LComponent::LComponent;
    void paint(DC* d) override{LComponent::paint(d);box(d,width(),height(),panel,edge);}
};
struct Choice:LDropdown{
    using LDropdown::LDropdown;
    LString caption;
    void paint(DC* d) override{
        LComponent::paint(d);
        box(d,width(),height(),isHovered()?lilac:panel,edge);
        d->setPenColor(LColor(isEnabled()?muted:0xc3c0d2));
        d->drawGlyphIcon(width()-28,(height()-16)/2,LGlyphIcon(LGlyphIcon::Chevron_Down,LGlyphIcon::Size_16));
        if(!caption.isEmpty()){
            d->setPenColor(LColor(ink));
            d->drawText(LRect(12,0,width()-40,height()),caption,ui(17),Lark::AlignLeft|Lark::AlignCenterV);
        }
    }
};
LLabel* label(LComponent* p,const char* text,int x,int y,int size=14,unsigned color=ink,bool bold=false){
    auto l=new LLabel(text,ui(size,bold),p);
    l->setColor(LPalette::GeneralText,LColor(color));l->setPosition(x,y);return l;
}
Button* button(LComponent* p,const char* text,int x,int y,int w,int h){
    auto b=new Button(text,p); b->setGeometry(x,y,w,h);return b;
}
LTextField* input(LComponent* p,const char* value,int x,int y,int width,int h){
    auto f=new Frame(p); f->setGeometry(x,y,width,h);
    auto t=new LTextField(value,f); t->setGeometry(4,3,width-8,h-6);
    t->setFont(ui(h==34?15:17)); t->setColor(LPalette::GeneralBase,LColor(panel));t->setColor(LPalette::GeneralBorder,LColor(panel));t->setColor(LPalette::HighlightBorder,LColor(lilac));
    t->setColor(LPalette::GeneralText,LColor(ink));return t;
}
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR,int){
    LWindowApplication app;
    LWindow w(948,806);
    w.setTitle("小风灵 · 界面验证");
    auto shell=new Shell(w.rootComponent());shell->setGeometry(0,0,948,806);
    label(shell,"小风灵",60,13,18,ink,true);
    auto rail=new LComponent(shell);rail->setGeometry(0,53,198,710);rail->setColor(LPalette::GeneralBase,LColor(side));
    label(rail,"小风灵",23,18,18,ink,true);label(rail,"黑神话：悟空",23,49,14,muted);
    label(rail,"● 待连接",24,635,13,muted);label(rail,"游戏前台生效",24,660,14,muted);
    label(shell,"黑神话：悟空 · 数值显示 MOD",22,775,14,muted);label(shell,"关于",897,775,14,muted);
    auto menu=new LComponent(rail);menu->setGeometry(12,94,174,202);
    menu->setLayout(LFlexLayout(LFlexLayout::Vertical,LFlexLayout::OnAxisTop,LFlexLayout::OffAxisFill,6));
    auto stack=new LStackedView(shell);stack->setGeometry(199,160,749,603);
    const char* names[]={"角色与战斗","四灾属性","配置管理","使用说明"};
    label(shell,"功能",224,87,15,muted);
    auto heading=label(shell,names[0],224,112,30,ink,true);
    heading->setAutoResize(false);heading->setSize(280,44);heading->setContentAlignment(Lark::AlignLeft|Lark::AlignCenterV);heading->setDrawBackground();
    Button* nav[4];
    for(int i=0;i<4;i++){
        auto page=new Parameters(stack);page->rows=i==0?6:i==1?4:0;
        if(stack->addPage(page)!=i)return 10;
        nav[i]=button(menu,names[i],0,0,174,46);nav[i]->nav=true;nav[i]->selected=i==0;
        nav[i]->clickSignal.connect([stack,i]{stack->setCurrentIndex(i);});
    }
    stack->pageChangeSignal.connect([&](int k){
        printf("page=%d\n",k);heading->setText(names[k]);
        for(auto b:nav){b->selected=b==nav[k];b->repaint();}
    });
    auto config=new Choice(shell);config->setGeometry(731,97,124,45);config->caption="默认配置";
    config->addItem("默认配置");config->addItem("配置二");
    auto save=button(shell,"保存",863,97,60,45);save->primary=true;
    const char* rows[]={"加速","攻击力","无限血","血量","血上限","棍势","寒","火","毒","雷"};
    const char* values[]={"","100","","500","1000","100","129","129","129","129"};
    LTextField* fields[10]={};Choice* lists[10]={};
    for(int i=0;i<10;i++){
        auto page=stack->page(i<6?0:1);
        int y=22+(i%6)*63;
        label(page,rows[i],25,y+5,18);
        button(page,i<6?"设置":"共用",228,y+1,44,31);
        if(values[i][0]){
            auto t=fields[i]=input(page,values[i],450,y,100,34);
            auto c=lists[i]=new Choice(page);c->setGeometry(555,y,40,34);
            for(auto v:{"100","129","500","1000"})c->addItem(v);
            c->selectSignal.connect([t](LActionItem* item){t->setText(item->text());t->setCaretPosition(t->text().length());});
            t->textChangeSignal.connect([i](const LString& v){printf("row=%d value=%s\n",i,v.toStdString().c_str());});
        }else label(page,"—",450,y+6,15,muted);
        if(i==1||i==2||i==4||i==6){
            auto s=new Switch("",page);s->setGeometry(681,y+4,43,25);
            s->stateChangeSignal.connect([&,i](LCheckBox::CheckState state){
                bool on=state==LCheckBox::Checked;printf("toggle=%d checked=%d\n",i,int(on));
                for(int j=i;j<=(i==6?9:i);j++)if(fields[j]){fields[j]->setReadOnly(on);lists[j]->setEnabled(!on);printf("lock=%d readonly=%d list=%d\n",j,int(fields[j]->isReadOnly()),int(lists[j]->isEnabled()));}
            });
        }else if(i<6){
            auto b=button(page,"执行",677,y,47,34);b->action=true;
            b->clickSignal.connect([b]{b->setText("模拟");printf("action\n");});
        }else label(page,"—",709,y+6,15,muted);
    }
    auto cfg=stack->page(2);label(cfg,"配置名称",25,29,17,muted);
    auto edit=input(cfg,"默认配置",102,19,224,45);
    label(cfg,"保存当前参数，或删除已有配置。快捷键单独保存。",25,81,17,muted);
    config->selectSignal.connect([=](LActionItem* item){config->caption=item->text();edit->setText(item->text());});
    save->clickSignal.connect([=]{config->caption=edit->text();config->repaint();printf("name=%s\n",edit->text().toStdString().c_str());});
    auto help=stack->page(3);
    label(help,"请将小风灵放到 CSharpLoader 根目录。",25,23,17,muted);
    label(help,"支持自定义快捷键与常用数值配置。",25,64,17,muted);
    label(help,"使用快捷键时，请将游戏切到前台。",25,105,17,muted);
    auto mini=button(shell,"—",820,7,40,38);mini->title=true;
    auto maxi=button(shell,"□",862,7,40,38);maxi->title=true;
    auto close=button(shell,"×",904,7,40,38);close->title=true;
    w.show();
    auto h=static_cast<HWND>(w.windowContext()->windowHandle());
    if(!IsWindow(h))return 11;
    SetWindowLongPtr(h,GWL_STYLE,(GetWindowLongPtr(h,GWL_STYLE)&~WS_OVERLAPPEDWINDOW)|WS_POPUP);
    if(!SetWindowPos(h,nullptr,0,0,948,806,SWP_FRAMECHANGED|SWP_NOZORDER|SWP_NOMOVE))return 12;
    mini->clickSignal.connect([h]{ShowWindow(h,SW_MINIMIZE);});
    maxi->clickSignal.connect([h]{ShowWindow(h,IsZoomed(h)?SW_RESTORE:SW_MAXIMIZE);});
    close->clickSignal.connect([h]{PostMessage(h,WM_CLOSE,0,0);});
    if(!SetWindowSubclass(h,bridge,1,0)||!PostMessage(h,WM_HOTKEY,101,0))return 13;
    int rc=app.exec();printf("synthetic=%d\n",int(delivered));
    return delivered?rc:14;
}
