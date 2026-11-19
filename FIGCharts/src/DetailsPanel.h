#pragma once
HWND detailsPanel=nullptr,detailsHeading=nullptr,detailsTable=nullptr,detailsTree=nullptr,detailsRaw=nullptr,detailsSummary=nullptr,detailsInspectorButton=nullptr;
LRESULT CALLBACK legendHeaderProc(HWND,UINT,WPARAM,LPARAM,UINT_PTR,DWORD_PTR);
void legendGridBorder(HDC,RECT);
constexpr int PropertiesDialogCommand=1980,DetailsInspectorCommand=1981;
bool detailsInspectors=false;RECT detailsSavedRect{};
void positionDetails(){if(!detailsPanel || detailsSavedRect.right<=detailsSavedRect.left)return;
    MONITORINFO monitor{sizeof(monitor)};GetMonitorInfo(MonitorFromRect(&detailsSavedRect,MONITOR_DEFAULTTONEAREST),&monitor);auto r=monitor.rcWork;
    int width=std::clamp(detailsSavedRect.right-detailsSavedRect.left,650L,r.right-r.left),height=std::clamp(detailsSavedRect.bottom-detailsSavedRect.top,260L,r.bottom-r.top);
    SetWindowPos(detailsPanel,nullptr,std::clamp(detailsSavedRect.left,r.left,r.right-width),std::clamp(detailsSavedRect.top,r.top,r.bottom-height),width,height,SWP_NOZORDER|SWP_NOACTIVATE);
}
bool detailsEnabled=false,detailsReady=false,updatingDetails=false;
void updateDetails();
#include "DetailsStudyTabs.h"
void setDetailsEnabled(bool enabled){
    detailsEnabled=enabled;
    if(auto menu=GetMenu(window))CheckMenuItem(menu,PropertiesDialogCommand,MF_BYCOMMAND|(enabled?MF_CHECKED:MF_UNCHECKED));
    if(!enabled){if(detailsPanel)ShowWindow(detailsPanel,SW_HIDE);if(detailsPicker)ShowWindow(detailsPicker,SW_HIDE);}else updateDetails();
    syncToolbar();
}
LRESULT CALLBACK detailsPanelProc(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR){
    if(msg==WM_COMMAND && LOWORD(wp)==DetailsStudySelect){showDetailsPicker();return 0;}
    if(msg==WM_COMMAND && LOWORD(wp)==DetailsInspectorCommand){detailsInspectors=!detailsInspectors;updateDetails();return 0;}
    if(msg==WM_CLOSE){setDetailsEnabled(false);return 0;}
    if(msg==WM_SIZE && detailsReady && !updatingDetails){updateDetails();return 0;}
    if(msg==WM_GETMINMAXINFO){auto size=reinterpret_cast<MINMAXINFO*>(lp);size->ptMinTrackSize={650,260};return 0;}
    if(msg>=WM_CTLCOLORMSGBOX && msg<=WM_CTLCOLORSTATIC)return themedControl(wp);
    if(msg==WM_NOTIFY){auto n=reinterpret_cast<NMHDR*>(lp);
        if(n->hwndFrom==detailsTabs&&n->code==TCN_SELCHANGE){detailsActiveTab=TabCtrl_GetCurSel(detailsTabs);updateDetails();return 0;}
        if(n->hwndFrom==detailsTable && n->code==NM_CUSTOMDRAW){auto draw=reinterpret_cast<NMLVCUSTOMDRAW*>(lp);
            if(draw->nmcd.dwDrawStage==CDDS_PREPAINT)return CDRF_NOTIFYITEMDRAW;
            if(draw->nmcd.dwDrawStage==CDDS_ITEMPREPAINT)return CDRF_NOTIFYSUBITEMDRAW;
            if(draw->nmcd.dwDrawStage==(CDDS_ITEMPREPAINT|CDDS_SUBITEM)){
                if(draw->nmcd.lItemlParam==1){
                    draw->clrTextBk=preferences.dark?RGB(104,47,39):RGB(255,220,201);
                    draw->clrText=preferences.dark?RGB(255,242,222):RGB(96,26,12);
                }
                return CDRF_NOTIFYPOSTPAINT;
            }
            if(draw->nmcd.dwDrawStage==(CDDS_ITEMPOSTPAINT|CDDS_SUBITEM)){
                RECT cell{};ListView_GetSubItemRect(detailsTable,static_cast<int>(draw->nmcd.dwItemSpec),draw->iSubItem,LVIR_BOUNDS,&cell);
                if(draw->iSubItem==0)cell.right=cell.left+ListView_GetColumnWidth(detailsTable,0);
                legendGridBorder(draw->nmcd.hdc,cell);return CDRF_DODEFAULT;
            }
        }
    }
    if(msg==WM_ERASEBKGND){RECT r;GetClientRect(h,&r);FillRect(reinterpret_cast<HDC>(wp),&r,appBackground());return 1;}
    return DefSubclassProc(h,msg,wp,lp);
}
void themeDetails(){
    if(!detailsPanel)return;
    // Keep the native themed frame, just like the legend windows. Empty theme
    // names are only appropriate for custom-painted child controls.
    SetWindowTheme(detailsPanel,nullptr,nullptr);
    themeTitleBar(detailsPanel);if(detailsPicker){themeTitleBar(detailsPicker);RedrawWindow(detailsPicker,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);}
    SetWindowPos(detailsPanel,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
    for(auto h:{detailsHeading,detailsTable,detailsTree,detailsRaw,detailsSummary,detailsTabs,detailsStudyButton}){
        SetWindowTheme(h,preferences.dark?L"":nullptr,preferences.dark?L"":nullptr);
        InvalidateRect(h,nullptr,TRUE);
    }
    ListView_SetBkColor(detailsTable,appBackgroundColor());ListView_SetTextBkColor(detailsTable,appBackgroundColor());ListView_SetTextColor(detailsTable,appTextColor());
    TreeView_SetBkColor(detailsTree,appBackgroundColor());TreeView_SetTextColor(detailsTree,appTextColor());TreeView_SetLineColor(detailsTree,preferences.dark?RGB(75,85,95):RGB(160,170,180));
    SetWindowSubclass(ListView_GetHeader(detailsTable),legendHeaderProc,1,0);
    for(auto h:{detailsTable,detailsTree,detailsRaw,detailsSummary})themedScroll::attach(h);
    RedrawWindow(detailsPanel,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
const StructuredStudy* activeStructured(){
    int index=detailsStudyIndex();return index<0?nullptr:data.studies[index].structured.get();
}
void updateDetails(){
    if(!detailsEnabled)return;
    auto study=activeStructured();
    if(updatingDetails)return;
    struct Updating {Updating(){updatingDetails=true;}~Updating(){updatingDetails=false;}} updating;
    if(!detailsPanel){
        WNDCLASSW wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandle(nullptr);wc.lpszClassName=L"FIGStudyProperties";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassW(&wc);
        detailsPanel=CreateWindowExW(WS_EX_CONTROLPARENT,wc.lpszClassName,L"Study Properties",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,1000,360,window,nullptr,nullptr,nullptr);
        SetWindowSubclass(detailsPanel,detailsPanelProc,1,0);
        detailsTabs=CreateWindowW(WC_TABCONTROLW,L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|TCS_FOCUSNEVER,0,30,600,28,detailsPanel,nullptr,nullptr,nullptr);
        SetWindowSubclass(detailsTabs,themedTabProc,11,0);SetWindowSubclass(detailsTabs,detailsTabsProc,12,0);SendMessage(detailsTabs,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
        detailsStudyButton=CreateWindowW(L"BUTTON",L"Study Selection",WS_CHILD|WS_VISIBLE|WS_TABSTOP,8,0,120,26,detailsPanel,reinterpret_cast<HMENU>(static_cast<INT_PTR>(DetailsStudySelect)),nullptr,nullptr);
        SendMessage(detailsStudyButton,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);iconButton(detailsStudyButton,2021,L"Study Selection");rebuildDetailsTabs();
        detailsHeading=CreateWindowW(L"STATIC",L"",WS_CHILD|WS_VISIBLE,8,0,0,0,detailsPanel,nullptr,nullptr,nullptr);
        detailsTable=CreateWindowW(WC_LISTVIEWW,L"",WS_CHILD|WS_BORDER|LVS_REPORT|LVS_SINGLESEL,0,0,0,0,detailsPanel,nullptr,nullptr,nullptr);
        ListView_SetExtendedListViewStyle(detailsTable,LVS_EX_FULLROWSELECT|LVS_EX_DOUBLEBUFFER);
        int column=0;for(auto label:{L"Tag",L"Direction",L"Trend",L"Weight",L"Score"}){LVCOLUMNW c{};c.mask=LVCF_TEXT|LVCF_WIDTH;c.pszText=const_cast<wchar_t*>(label);c.cx=column==0?190:100;ListView_InsertColumn(detailsTable,column++,&c);}
        detailsTree=CreateWindowW(WC_TREEVIEWW,L"",WS_CHILD|WS_VISIBLE|WS_BORDER|TVS_HASLINES|TVS_HASBUTTONS|TVS_LINESATROOT,0,0,0,0,detailsPanel,nullptr,nullptr,nullptr);
        detailsRaw=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL,0,0,0,0,detailsPanel,nullptr,nullptr,nullptr);
        detailsSummary=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL,0,0,0,0,detailsPanel,nullptr,nullptr,nullptr);
        for(auto h:{detailsHeading,detailsTable,detailsTree,detailsRaw,detailsSummary})SendMessage(h,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
        for(auto h:{detailsTree,detailsRaw,detailsSummary})SetPropW(h,L"FIGCharts.PanelFont",reinterpret_cast<HANDLE>(1));
        addPanelFontControls(detailsPanel,3,8,0);
        detailsInspectorButton=CreateWindowW(L"BUTTON",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_OWNERDRAW,0,0,28,26,detailsPanel,reinterpret_cast<HMENU>(static_cast<INT_PTR>(DetailsInspectorCommand)),nullptr,nullptr);
        iconButton(detailsInspectorButton,2018,L"Show/hide properties and JSON (always shown for unsupported schemas)");
        positionDetails();themeDetails();themeTitleBar(detailsPanel);detailsReady=true;
    }
    RECT r;GetClientRect(detailsPanel,&r);int height=std::max(180L,r.bottom);int width=std::max(600L,r.right);


    auto bar=data.time.empty()?SIZE_MAX:selectedBar();auto value=study?study->at(bar):nullptr;
    std::wstring heading=study?wide(data.studies[detailsStudyIndex()].name)+L" \u2014 "+timestamp(displayedData().time[bar]):L"Use Study Selection to add JSON studies";
    auto type=value?value->get("Type"):nullptr;auto schema=value?value->get("SchemaVersion"):nullptr;
    bool trend=(type&&type->text=="TrendScore"&&schema&&schema->kind=='0'&&schema->raw=="1") || (value&&study&&study->legacyTrendScore&&!type&&!schema);
    bool triggers=type&&type->text=="TriggerCandidates"&&schema&&schema->kind=='0'&&schema->raw=="1";
    // V2 retains GroupTransitions/Filters and adds per-filter diagnostic readings.
    bool decision=type && type->text=="MarketTrendDecision" && schema && schema->kind=='0' && (schema->raw=="1" || schema->raw=="2");
    int mode=decision?3:triggers?2:trend?1:0;
    bool forcedInspector=value && mode==0,inspectors=detailsInspectors||forcedInspector;
    EnableWindow(detailsInspectorButton,!forcedInspector);
    auto toggled=reinterpret_cast<HANDLE>(static_cast<INT_PTR>(inspectors));if(GetPropW(detailsInspectorButton,L"FIGCharts.ToggleOn")!=toggled){SetPropW(detailsInspectorButton,L"FIGCharts.ToggleOn",toggled);InvalidateRect(detailsInspectorButton,nullptr,FALSE);}
    if(!value)heading+=L" \u2014 No data for this bar";
    else if(decision)heading+=L" \u2014 "+wide(jsonProperty(*value,"Event"));
    else if(trend){auto overall=value->get("Overall");if(overall)heading+=L" \u2014 Overall: "+wide(overall->raw);}
    static std::wstring lastHeading;
    if(heading!=lastHeading){SetWindowTextW(detailsHeading,heading.c_str());lastHeading=heading;}
    static std::string lastPayload;static bool hadPayload=false;static int lastMode=-1;static std::string lastStudy;
    std::string currentStudy=study?data.studies[detailsStudyIndex()].name:"";
    bool changed=lastStudy!=currentStudy || lastMode!=mode || hadPayload!=(value!=nullptr)||(value&&lastPayload!=value->raw);
    if(changed){lastStudy=currentStudy;lastMode=mode;lastPayload=value?value->raw:"";hadPayload=value!=nullptr;
    const bool tableVisible=(GetWindowLongPtr(detailsTable,GWL_STYLE)&WS_VISIBLE)!=0;
    for(auto h:{detailsTable,detailsTree,detailsRaw})SendMessage(h,WM_SETREDRAW,FALSE,0);
    // Stable Tag identities preserve selection across reordered tag arrays.
    wchar_t selected[1024]{};int selectedRow=ListView_GetNextItem(detailsTable,-1,LVNI_SELECTED);if(selectedRow>=0)ListView_GetItemText(detailsTable,selectedRow,0,selected,1024);
    ListView_DeleteAllItems(detailsTable);TreeView_DeleteAllItems(detailsTree);
    const wchar_t* trendColumns[]{L"Tag",L"Direction",L"Trend",L"Weight",L"Score"};
    const wchar_t* decisionColumns[]{L"Action",L"Group / Trend",L"Value vs threshold",L"Count / required",L"Result"};
    const wchar_t* triggerColumns[]{L"Order",L"BasicTrigger",L"TriggerValue",L"Side",L"Direction"};
    for(int col=0;col<5;++col){LVCOLUMNW column{};column.mask=LVCF_TEXT;column.pszText=const_cast<wchar_t*>((decision?decisionColumns:triggers?triggerColumns:trendColumns)[col]);ListView_SetColumn(detailsTable,col,&column);}
    SetWindowTextW(detailsSummary,triggers?wide(triggerSummary(*value)).c_str():L"");
    if(triggers){auto items=value->get("Candidates");auto evaluated=value->get("CandidatesEvaluated");
        if(items && items->kind=='[' && !(evaluated&&evaluated->kind=='f'))for(const auto& item:items->children){
            // Array order and every occurrence are authoritative. No sorting,
            // deduplication or inferred selected-row highlighting.
            int row=ListView_GetItemCount(detailsTable),col=0;
            for(auto key:{"Order","BasicTrigger","TriggerValue","Side","Direction"}){
                auto text=wide(col==4?triggerDirection(item.get("Side")):jsonProperty(item,key));
                if(col==0){LVITEMW cell{};cell.mask=LVIF_TEXT;cell.iItem=row;cell.pszText=text.data();ListView_InsertItem(detailsTable,&cell);}
                else ListView_SetItemText(detailsTable,row,col,text.data());++col;
            }
        }
    }
    if(decision){
        const auto* groups=value->get("GroupTransitions");
        if(groups && groups->kind=='{') for(size_t g=0;g<groups->keys.size();++g){
            const auto& group=groups->children[g];
            auto action=jsonProperty(group,"Action");
            const auto* filters=group.get("Filters");
            if(!filters || filters->kind!='{')continue;
            for(size_t f=0;f<filters->keys.size();++f){
                const auto& filter=filters->children[f];
                auto result=jsonProperty(filter,"Result");
                std::string readings;
                for(const auto& key:filter.keys){
                    if(key=="Result" || key=="ConfirmationCount" || key=="RequiredBars")continue;
                    if(!readings.empty())readings+="   |   ";
                    readings+=key+" "+jsonProperty(filter,key);
                }
                std::wstring cells[]{wide(action),wide(groups->keys[g]+" / "+filters->keys[f]),wide(readings),
                    wide(jsonProperty(filter,"ConfirmationCount")+" / "+jsonProperty(filter,"RequiredBars")),wide(result)};
                LVITEMW item{};item.mask=LVIF_TEXT|LVIF_PARAM;item.iItem=ListView_GetItemCount(detailsTable);
                item.pszText=cells[0].data();item.lParam=action=="Exit" && result=="Triggered exit";
                int row=ListView_InsertItem(detailsTable,&item);
                for(int col=1;col<5;++col)ListView_SetItemText(detailsTable,row,col,cells[col].data());
            }
        }
    }
    if(trend){auto tags=value->get("TagScores");if(tags&&tags->kind=='[')for(const auto& tag:tags->children){int row=ListView_GetItemCount(detailsTable);int col=0;std::wstring identity;for(auto key:{"Tag","Direction","Trend","Weight","Score"}){auto cell=tag.get(key);auto text=cell?wide(cell->kind=='"'?cell->text:cell->raw):L"";if(col==0){identity=text;LVITEMW item{};item.mask=LVIF_TEXT;item.iItem=row;item.pszText=text.data();ListView_InsertItem(detailsTable,&item);}else ListView_SetItemText(detailsTable,row,col,text.data());++col;}if(identity==selected)ListView_SetItemState(detailsTable,row,LVIS_SELECTED,LVIS_SELECTED);}}
    auto add=[&](auto&& self,const JsonValue& node,HTREEITEM parent,const std::string& name)->void{
        auto label=wide(name+(node.children.empty()?": "+node.raw:node.kind=='{'?" { }":" [ ]"));TVINSERTSTRUCTW insert{};insert.hParent=parent;insert.hInsertAfter=TVI_LAST;insert.item.mask=TVIF_TEXT;insert.item.pszText=label.data();auto item=TreeView_InsertItem(detailsTree,&insert);
        for(size_t i=0;i<node.children.size();++i)self(self,node.children[i],item,node.kind=='{'?node.keys[i]:"["+std::to_string(i)+"]");if(parent==TVI_ROOT)TreeView_Expand(detailsTree,item,TVE_EXPAND);
    };
    if(value)add(add,*value,TVI_ROOT,"Properties");
    SetWindowTextW(detailsRaw,value?wide(value->raw).c_str():L"");
    for(auto h:{detailsTable,detailsTree,detailsRaw}){SendMessage(h,WM_SETREDRAW,TRUE,0);InvalidateRect(h,nullptr,FALSE);}
    if(!tableVisible)ShowWindow(detailsTable,SW_HIDE);
    }
    // Cursor refreshes must not repeatedly move controls or invalidate font buttons.
    static int layoutWidth=-1,layoutHeight=-1,layoutBottom=-1;
    static int layoutMode=-1;static bool layoutInspectors=false;
    if(width!=layoutWidth || height!=layoutHeight || r.bottom!=layoutBottom || mode!=layoutMode || inspectors!=layoutInspectors){
    layoutWidth=width;layoutHeight=height;layoutBottom=r.bottom;layoutMode=mode;layoutInspectors=inspectors;

    MoveWindow(detailsStudyButton,width-192,0,28,26,TRUE);
    MoveWindow(detailsTabs,8,30,width-16,28,TRUE);
    MoveWindow(detailsHeading,8,62,width-16,24,TRUE);
    layoutPanelFontControls(detailsPanel,width-116,0);
    MoveWindow(detailsInspectorButton,width-152,0,28,26,TRUE);
    int rightStart=mode?(inspectors?width/2:width):8;
    int rightWidth=width-rightStart-8,body=height-96,treeHeight=body*3/5;
    ShowWindow(detailsTable,mode?SW_SHOW:SW_HIDE);
    ShowWindow(detailsSummary,triggers?SW_SHOW:SW_HIDE);
    if(mode){
        int summaryHeight=triggers?48:0;
        if(triggers)MoveWindow(detailsSummary,8,88,rightStart-16,summaryHeight,TRUE);
        MoveWindow(detailsTable,8,88+summaryHeight,rightStart-16,body-summaryHeight,TRUE);
        int available=std::max(220,rightStart-36),tagWidth=triggers?available/8:available*36/100;
        if(decision){
            const int widths[]{68,205,std::max(285,available-68-205-125-155),125,155};
            for(int col=0;col<5;++col)ListView_SetColumnWidth(detailsTable,col,widths[col]);
        }else{
        ListView_SetColumnWidth(detailsTable,0,tagWidth);
        for(int col=1;col<5;++col)ListView_SetColumnWidth(detailsTable,col,(available-tagWidth)/4);
        }
    }
    if(inspectors){MoveWindow(detailsTree,rightStart,88,rightWidth,treeHeight,TRUE);
    MoveWindow(detailsRaw,rightStart,92+treeHeight,rightWidth,body-treeHeight-4,TRUE);}
    }
    ShowWindow(detailsTree,inspectors?SW_SHOW:SW_HIDE);ShowWindow(detailsRaw,inspectors?SW_SHOW:SW_HIDE);
    if(!restoringWorkspace && !(GetWindowLongPtr(detailsPanel,GWL_STYLE)&WS_VISIBLE))ShowWindow(detailsPanel,SW_SHOWNOACTIVATE);
}

















