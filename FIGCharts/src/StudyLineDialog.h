#pragma once
enum { LineEnabled=2300, LineOverlay, LineColor, LinePattern, LineWidth, LineType, LineDecimals };
HWND studyLineWindow=nullptr;
StudyEntry studyLineDraft;
std::string studyLineName,clickedStudyName;
std::filesystem::path studyLineSource;
POINT clickedStudyPoint{};
DWORD clickedStudyTime=0;
void closeStudyLineProperties(HWND hwnd){
    // Activate the owner before destroying the active dialog so Windows does not
    // choose an unrelated application as the next foreground window.
    if(IsWindow(window) && IsWindowVisible(window)){SetForegroundWindow(window);SetActiveWindow(window);SetFocus(window);}
    DestroyWindow(hwnd);
}

void updateLineColorButton(){
    wchar_t text[32];swprintf_s(text,L"#%06X...",studyLineDraft.color);
    SetDlgItemTextW(studyLineWindow,LineColor,text);
    InvalidateRect(GetDlgItem(studyLineWindow,LineColor),nullptr,TRUE);
}
LRESULT CALLBACK studyLineProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_DRAWITEM && wp==LineColor){
        auto item=reinterpret_cast<DRAWITEMSTRUCT*>(lp);auto dc=item->hDC;int saved=SaveDC(dc);
        int color=studyLineDraft.color,r=(color>>16)&255,g=(color>>8)&255,b=color&255;
        auto brush=CreateSolidBrush(RGB(r,g,b));FillRect(dc,&item->rcItem,brush);DeleteObject(brush);
        RECT bounds=item->rcItem;InflateRect(&bounds,-4,-4);
        auto interior=CreateSolidBrush((item->itemState&ODS_SELECTED)?RGB(55,85,115):preferences.dark?RGB(38,50,66):RGB(238,242,247));
        FillRect(dc,&bounds,interior);DeleteObject(interior);
        SetBkMode(dc,TRANSPARENT);SetTextColor(dc,appTextColor());SelectObject(dc,font);
        wchar_t text[32]{};GetWindowTextW(item->hwndItem,text,32);
        if(item->itemState&ODS_SELECTED)OffsetRect(&bounds,1,1);
        DrawTextW(dc,text,-1,&bounds,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        if(item->itemState&ODS_FOCUS){InflateRect(&bounds,-4,-4);DrawFocusRect(dc,&bounds);}
        RestoreDC(dc,saved);return TRUE;
    }
    if(msg>=WM_CTLCOLORMSGBOX && msg<=WM_CTLCOLORSTATIC)return themedControl(wp);
    if(msg==WM_CLOSE){closeStudyLineProperties(hwnd);return 0;}
    if(msg==WM_DESTROY){studyLineWindow=nullptr;return 0;}
    if(msg==WM_COMMAND){
        int id=LOWORD(wp);
        if(id==IDCANCEL){closeStudyLineProperties(hwnd);return 0;}
        if(id==LineColor){
            static COLORREF custom[16]{};auto color=studyLineDraft.color;
            CHOOSECOLORW picker{sizeof(picker)};picker.hwndOwner=hwnd;picker.lpCustColors=custom;
            picker.rgbResult=RGB((color>>16)&255,(color>>8)&255,color&255);picker.Flags=CC_FULLOPEN|CC_RGBINIT;
            if(ChooseColorW(&picker)){studyLineDraft.color=(GetRValue(picker.rgbResult)<<16)|(GetGValue(picker.rgbResult)<<8)|GetBValue(picker.rgbResult);updateLineColorButton();}
            return 0;
        }
        if(id==IDOK){
            auto found=std::find_if(options.studies.begin(),options.studies.end(),[](const auto& entry){return data.studies[entry.index].name==studyLineName;});
            if(currentFile!=studyLineSource || found==options.studies.end()){
                MessageBoxW(hwnd,L"This study is no longer in the current chart.",L"Line properties",MB_OK|MB_ICONINFORMATION);closeStudyLineProperties(hwnd);return 0;
            }
            studyLineDraft.enabled=IsDlgButtonChecked(hwnd,LineEnabled)==BST_CHECKED;
            studyLineDraft.overlay=IsDlgButtonChecked(hwnd,LineOverlay)==BST_CHECKED;
            studyLineDraft.pattern=static_cast<int>(SendDlgItemMessage(hwnd,LinePattern,CB_GETCURSEL,0,0));
            studyLineDraft.width=1+static_cast<int>(SendDlgItemMessage(hwnd,LineWidth,CB_GETCURSEL,0,0));
            studyLineDraft.decimals=static_cast<int>(SendDlgItemMessage(hwnd,LineDecimals,CB_GETCURSEL,0,0));
            auto type=SendDlgItemMessage(hwnd,LineType,CB_GETCURSEL,0,0);
            studyLineDraft.type=static_cast<int>(SendDlgItemMessage(hwnd,LineType,CB_GETITEMDATA,type,0));
            studyLineDraft.index=found->index;studyLineDraft.order=found->order;
            normalizeStudyType(studyLineDraft,data.studies[found->index]);
            *found=studyLineDraft;int row=static_cast<int>(found-options.studies.begin());
            options.activeStudy=row;
            try{studyChanged(row);}catch(const std::exception& e){MessageBoxA(hwnd,e.what(),"Line properties",MB_OK|MB_ICONERROR);return 0;}
            closeStudyLineProperties(hwnd);return 0;
        }
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
void showStudyLineProperties(int row){
    if(row<0 || row>=static_cast<int>(options.studies.size()))return;
    if(studyLineWindow)DestroyWindow(studyLineWindow);
    studyLineDraft=options.studies[row];studyLineName=data.studies[studyLineDraft.index].name;studyLineSource=currentFile;
    WNDCLASSW wc{};wc.lpfnWndProc=studyLineProc;wc.hInstance=GetModuleHandle(nullptr);wc.lpszClassName=L"FIGChartsLineProperties";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=appBackground();RegisterClassW(&wc);
    RECT owner{};GetWindowRect(window,&owner);
    studyLineWindow=CreateWindowExW(WS_EX_DLGMODALFRAME|WS_EX_CONTROLPARENT,wc.lpszClassName,(L"Line properties - "+wide(studyLineName)).c_str(),WS_CAPTION|WS_SYSMENU,owner.left+80,owner.top+80,400,355,window,nullptr,wc.hInstance,nullptr);
    auto control=[&](const wchar_t* cls,const wchar_t* text,int id,DWORD style,int x,int y,int width,int height){
        auto h=CreateWindowW(cls,text,WS_CHILD|WS_VISIBLE|style,x,y,width,height,studyLineWindow,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),wc.hInstance,nullptr);
        SendMessage(h,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);return h;
    };
    control(L"BUTTON",L"Enabled",LineEnabled,WS_TABSTOP|BS_AUTOCHECKBOX,20,15,130,25);
    control(L"BUTTON",L"Overlay on price chart",LineOverlay,WS_TABSTOP|BS_AUTOCHECKBOX,155,15,210,25);
    CheckDlgButton(studyLineWindow,LineEnabled,studyLineDraft.enabled?BST_CHECKED:BST_UNCHECKED);
    CheckDlgButton(studyLineWindow,LineOverlay,studyLineDraft.overlay?BST_CHECKED:BST_UNCHECKED);
    bool paired=!data.studies[studyLineDraft.index].channelLower.empty();EnableWindow(GetDlgItem(studyLineWindow,LineOverlay),!paired);
    const wchar_t* labels[]{L"Color",L"Line style",L"Thickness",L"Study type",L"Decimal places"};
    for(int i=0;i<5;++i){control(L"STATIC",labels[i],0,0,20,55+i*40,125,24);control(i?L"COMBOBOX":L"BUTTON",L"",LineColor+i,WS_TABSTOP|(i?CBS_DROPDOWNLIST|WS_VSCROLL:BS_OWNERDRAW),155,50+i*40,210,i?240:28);}
    SetPropW(GetDlgItem(studyLineWindow,LineColor),L"FIGCharts.CustomColorButton",reinterpret_cast<HANDLE>(1));
    updateLineColorButton();
    auto add=[&](int id,const std::wstring& text){return SendDlgItemMessageW(studyLineWindow,id,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(text.c_str()));};
    for(auto name:lineNames)add(LinePattern,name);
    for(int i=1;i<=6;++i)add(LineWidth,std::to_wstring(i)+L" pt");
    for(int i=0;i<=10;++i)add(LineDecimals,std::to_wstring(i));
    for(int type=0;type<=channelType;++type){
        if(paired?(type!=0&&type!=channelType):type==channelType)continue;
        auto item=add(LineType,studyTypeNames[type]);SendDlgItemMessage(studyLineWindow,LineType,CB_SETITEMDATA,item,type);
        if(type==studyLineDraft.type)SendDlgItemMessage(studyLineWindow,LineType,CB_SETCURSEL,item,0);
    }
    SendDlgItemMessage(studyLineWindow,LinePattern,CB_SETCURSEL,studyLineDraft.pattern,0);
    SendDlgItemMessage(studyLineWindow,LineWidth,CB_SETCURSEL,studyLineDraft.width-1,0);
    SendDlgItemMessage(studyLineWindow,LineDecimals,CB_SETCURSEL,studyLineDraft.decimals,0);
    control(L"BUTTON",L"Apply",IDOK,WS_TABSTOP|BS_DEFPUSHBUTTON,175,265,90,28);
    control(L"BUTTON",L"Cancel",IDCANCEL,WS_TABSTOP,275,265,90,28);
    applyTheme();
    ShowWindow(studyLineWindow,testing?SW_HIDE:SW_SHOW);
    if(!testing){SetForegroundWindow(studyLineWindow);SetFocus(GetDlgItem(studyLineWindow,LineEnabled));}
}
