#pragma once
HWND detailsTabs=nullptr,detailsStudyButton=nullptr,detailsPicker=nullptr,detailsFilter=nullptr,detailsChoices=nullptr;
std::vector<std::string> detailsStudyNames;
int detailsActiveTab=-1;
constexpr int DetailsStudySelect=1985,DetailsStudyFilter=1986,DetailsStudyList=1987,DetailsStudyAdd=1988;
int detailsStudyIndex(){
    if(detailsActiveTab<0 || detailsActiveTab>=static_cast<int>(detailsStudyNames.size()))return -1;
    for(size_t i=0;i<data.studies.size();++i)if(data.studies[i].structured && data.studies[i].name==detailsStudyNames[detailsActiveTab])return static_cast<int>(i);
    return -1;
}
void refreshDetailsChoices(){
    if(!detailsChoices)return;
    int length=GetWindowTextLengthW(detailsFilter);std::wstring query(length+1,L'\0');GetWindowTextW(detailsFilter,query.data(),length+1);query.resize(length);
    SendMessage(detailsChoices,WM_SETREDRAW,FALSE,0);SendMessage(detailsChoices,LB_RESETCONTENT,0,0);
    for(size_t i=0;i<data.studies.size();++i){auto& study=data.studies[i];if(!study.structured || std::find(detailsStudyNames.begin(),detailsStudyNames.end(),study.name)!=detailsStudyNames.end())continue;
        auto name=wide(study.name);if(!query.empty()&&!StrStrIW(name.c_str(),query.c_str()))continue;
        auto row=SendMessageW(detailsChoices,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(name.c_str()));SendMessage(detailsChoices,LB_SETITEMDATA,row,i);
    }
    SendMessage(detailsChoices,LB_SETCURSEL,0,0);EnableWindow(GetDlgItem(detailsPicker,DetailsStudyAdd),SendMessage(detailsChoices,LB_GETCOUNT,0,0)>0);
    SendMessage(detailsChoices,WM_SETREDRAW,TRUE,0);InvalidateRect(detailsChoices,nullptr,TRUE);
}
void rebuildDetailsTabs(){
    if(detailsTabs){TabCtrl_DeleteAllItems(detailsTabs);for(size_t i=0;i<detailsStudyNames.size();++i){auto title=wide(detailsStudyNames[i])+L"    x";TCITEMW item{};item.mask=TCIF_TEXT;item.pszText=title.data();TabCtrl_InsertItem(detailsTabs,static_cast<int>(i),&item);}TabCtrl_SetCurSel(detailsTabs,detailsActiveTab);}
    refreshDetailsChoices();
}
void reconcileDetailsTabs(){
    std::string selected=detailsActiveTab>=0&&detailsActiveTab<static_cast<int>(detailsStudyNames.size())?detailsStudyNames[detailsActiveTab]:"";
    std::erase_if(detailsStudyNames,[](const auto& name){return std::none_of(data.studies.begin(),data.studies.end(),[&](const auto& study){return study.structured&&study.name==name;});});
    auto found=std::find(detailsStudyNames.begin(),detailsStudyNames.end(),selected);
    detailsActiveTab=detailsStudyNames.empty()?-1:found==detailsStudyNames.end()?0:static_cast<int>(found-detailsStudyNames.begin());rebuildDetailsTabs();
}
void addDetailsStudy(int index){
    if(index<0 || index>=static_cast<int>(data.studies.size()) || !data.studies[index].structured)return;
    const auto& name=data.studies[index].name;auto it=std::find(detailsStudyNames.begin(),detailsStudyNames.end(),name);
    if(it==detailsStudyNames.end()){detailsStudyNames.push_back(name);detailsActiveTab=static_cast<int>(detailsStudyNames.size()-1);}else detailsActiveTab=static_cast<int>(it-detailsStudyNames.begin());
    rebuildDetailsTabs();updateDetails();
}
void removeDetailsTab(int index){
    if(index<0||index>=static_cast<int>(detailsStudyNames.size()))return;
    detailsStudyNames.erase(detailsStudyNames.begin()+index);if(detailsActiveTab>index)--detailsActiveTab;
    detailsActiveTab=detailsStudyNames.empty()?-1:std::min(detailsActiveTab,static_cast<int>(detailsStudyNames.size()-1));rebuildDetailsTabs();updateDetails();
}
LRESULT CALLBACK detailsTabsProc(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR){
    if(msg==WM_LBUTTONDOWN){TCHITTESTINFO hit{};hit.pt={GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};int index=TabCtrl_HitTest(h,&hit);RECT r{};if(index>=0&&TabCtrl_GetItemRect(h,index,&r)&&hit.pt.x>=r.right-24){removeDetailsTab(index);return 0;}}
    if(msg==WM_KEYDOWN && wp==VK_DELETE){removeDetailsTab(detailsActiveTab);return 0;}
    return DefSubclassProc(h,msg,wp,lp);
}
LRESULT CALLBACK detailsPickerProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    if(msg>=WM_CTLCOLORMSGBOX&&msg<=WM_CTLCOLORSTATIC)return themedControl(wp);
    if(msg==WM_ERASEBKGND){RECT r;GetClientRect(h,&r);FillRect(reinterpret_cast<HDC>(wp),&r,appBackground());return 1;}
    if(msg==WM_CLOSE){ShowWindow(h,SW_HIDE);return 0;}
    if(msg==WM_SIZE){RECT r;GetClientRect(h,&r);MoveWindow(detailsFilter,12,12,r.right-24,26,TRUE);MoveWindow(detailsChoices,12,48,r.right-24,std::max(60L,r.bottom-102),TRUE);MoveWindow(GetDlgItem(h,DetailsStudyAdd),r.right-112,r.bottom-42,100,30,TRUE);return 0;}
    if(msg==WM_COMMAND){int id=LOWORD(wp);if(id==DetailsStudyFilter&&HIWORD(wp)==EN_CHANGE){refreshDetailsChoices();return 0;}
        if(id==DetailsStudyAdd || (id==DetailsStudyList&&HIWORD(wp)==LBN_DBLCLK)){auto row=SendMessage(detailsChoices,LB_GETCURSEL,0,0);if(row!=LB_ERR)addDetailsStudy(static_cast<int>(SendMessage(detailsChoices,LB_GETITEMDATA,row,0)));return 0;}
    }
    return DefWindowProcW(h,msg,wp,lp);
}
void showDetailsPicker(){
    if(!detailsPicker){WNDCLASSW wc{};wc.lpfnWndProc=detailsPickerProc;wc.hInstance=GetModuleHandle(nullptr);wc.lpszClassName=L"FIGJsonStudyPicker";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassW(&wc);
        detailsPicker=CreateWindowExW(WS_EX_CONTROLPARENT,wc.lpszClassName,L"Study Selection - JSON studies",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,470,420,detailsPanel,nullptr,wc.hInstance,nullptr);
        detailsFilter=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL,0,0,0,0,detailsPicker,reinterpret_cast<HMENU>(static_cast<INT_PTR>(DetailsStudyFilter)),nullptr,nullptr);
        preserveInputCursor(detailsFilter);
        SendMessage(detailsFilter,EM_SETCUEBANNER,TRUE,reinterpret_cast<LPARAM>(L"Type to filter JSON studies"));
        detailsChoices=CreateWindowW(L"LISTBOX",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,0,0,0,0,detailsPicker,reinterpret_cast<HMENU>(static_cast<INT_PTR>(DetailsStudyList)),nullptr,nullptr);
        auto add=CreateWindowW(L"BUTTON",L"Add",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,0,0,detailsPicker,reinterpret_cast<HMENU>(static_cast<INT_PTR>(DetailsStudyAdd)),nullptr,nullptr);SetWindowSubclass(add,themedButtonProc,10,0);
        for(auto control:{detailsFilter,detailsChoices,add})SendMessage(control,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
        themedScroll::attach(detailsChoices);SendMessage(detailsPicker,WM_SIZE,0,0);
    }
    themeTitleBar(detailsPicker);refreshDetailsChoices();ShowWindow(detailsPicker,SW_SHOWNOACTIVATE);if(!testing){SetForegroundWindow(detailsPicker);SetFocus(detailsFilter);}
}

