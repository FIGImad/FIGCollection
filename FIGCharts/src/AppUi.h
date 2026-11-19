#pragma once
enum {
    OpenCsv = 1000, OpenBinary, Refresh, ExitApp, About, Settings, AddStudiesMenu, CopyImage,
    AddTitle, EditSelected, ZoomAll, EnableLegend, DisableLegend, AddFinancial, NextSignal, PreviousSignal, BackgroundRulesMenu, LoadWorkspaceMenu, SaveWorkspaceMenu, SaveWorkspaceAsMenu, NewWorkspaceMenu,
    DefaultType = 1100, ThemeChoice, TimeChoice, ShowLegendSetting, ShowFinancialLegendSetting, ChartTitle,
    ApplyPreferences, ClosePreferences, SignalReport, CsvExportPath, CsvExportBrowse, OpenDatabase, SettingsTabs, DatabaseConnection, TestDatabase, DatabaseList, LoadDatabase, DatabaseHistory, DatabasePerformance, ShowDatabasePerformance, LiveMode, LivePollInterval, ExtendPricesAndStudies, DatabaseDsn, DatabaseName, DatabaseUser, DatabasePassword, RefreshDsns
};
HWND settingsWindow = nullptr;
std::vector<HWND> generalSettings,databaseSettings,liveSettings;
void settingsTab(){int tab=TabCtrl_GetCurSel(GetDlgItem(settingsWindow,SettingsTabs));for(auto h:generalSettings)ShowWindow(h,tab==0?SW_SHOW:SW_HIDE);for(auto h:databaseSettings)ShowWindow(h,tab==1?SW_SHOW:SW_HIDE);for(auto h:liveSettings)ShowWindow(h,tab==2?SW_SHOW:SW_HIDE);}

int32_t databaseHistoryLimit=0;
constexpr UINT_PTR LiveTimer=3,LiveResultTimer=4;
UINT livePollingMilliseconds(){return static_cast<UINT>(preferences.livePollSeconds)*1000;}
bool liveRetrying=false;
bool liveMode=false;uint64_t liveGeneration=0,pollGeneration=0;
std::future<CsvData> liveRequest;std::filesystem::path pollSource;std::wstring pollConnection;
bool databaseSource(){return currentFile.wstring().starts_with(L"database:")&&!data.time.empty();}
void stopLiveMode(){liveMode=false;liveRetrying=false;++liveGeneration;if(window){KillTimer(window,LiveTimer);if(!liveRequest.valid())KillTimer(window,LiveResultTimer);}}
void restoreLiveMode(bool enabled){
 stopLiveMode();
 if(enabled&&databaseSource()){liveMode=true;SetTimer(window,LiveTimer,livePollingMilliseconds(),nullptr);}
}
constexpr int ProjectionFirst=2250;
void syncLiveMode(){
 bool enabled=databaseSource();if(!enabled&&liveMode)stopLiveMode();
 if(auto menu=GetMenu(window)){for(int i=0;i<5;++i){
  EnableMenuItem(menu,ProjectionFirst+i,MF_BYCOMMAND|(enabled?MF_ENABLED:MF_GRAYED));
  CheckMenuItem(menu,ProjectionFirst+i,MF_BYCOMMAND|(projectionMode==i?MF_CHECKED:MF_UNCHECKED));
 }EnableMenuItem(menu,LiveMode,MF_BYCOMMAND|(enabled?MF_ENABLED:MF_GRAYED));CheckMenuItem(menu,LiveMode,MF_BYCOMMAND|(liveMode?MF_CHECKED:MF_UNCHECKED));}
}
void showSignalReport();
void refreshSignalReport();
CsvData cachedProjection;
bool setProjection(const CsvData& tail,bool rebuild){
 if(!projectionMode)return false;
 if(!tail.time.empty()){
  cachedProjection=tail;
  bool wasWaiting=usingPreviousProjection;
  usingPreviousProjection=false;
  if(rebuild || projectionView.time.empty())projectionView=data;
  bool changed=mergeDatabaseTail(projectionView,tail);
  if(changed && legendDisplayBar>=data.time.size()){
   legendDisplayBar=SIZE_MAX;std::fill(legendValueBars.begin(),legendValueBars.end(),SIZE_MAX);
  }
  return changed || wasWaiting;
 }
 if(!rebuild)return false;
 // A real bar can arrive before FIGMarketLive finishes its replacement scenarios.
 size_t used=std::upper_bound(cachedProjection.time.begin(),cachedProjection.time.end(),data.time.back())-cachedProjection.time.begin();
 auto trim=[used](auto& values){values.erase(values.begin(),values.begin()+used);};
 for(auto values:{&cachedProjection.time,&cachedProjection.open,&cachedProjection.high,&cachedProjection.low,&cachedProjection.close,&cachedProjection.volume})trim(*values);
 for(auto& study:cachedProjection.studies)trim(study.values);
 usingPreviousProjection=!cachedProjection.time.empty();
 if(usingPreviousProjection){projectionView=data;mergeDatabaseTail(projectionView,cachedProjection);}
 else projectionView={};
 return true;
}
bool applyLiveBars(const CsvData& incoming,const CsvData& tail={}){
    bool follow=options.panExtra>=0&&options.first+options.count>=data.time.size();double anchor=data.time[std::min(options.first,data.time.size()-1)];
    auto inspected=selectedBar();bool hadCrosshair=crossVisible;
    size_t changedFrom=incoming.time.empty()?data.time.size():static_cast<size_t>(std::lower_bound(data.time.begin(),data.time.end(),incoming.time.front())-data.time.begin());
    auto oldSize=data.time.size();double buffer=std::max(0.0,options.panExtra);
    auto studies=data.studies.size();
    if(mergeDatabaseTail(data,incoming)){
     if(studies!=data.studies.size())restoreStudies(false);
     if(follow){options.first=data.time.size()>options.count?data.time.size()-options.count:0;options.panExtra=std::max(0.0,buffer-static_cast<double>(data.time.size()-oldSize));pendingExtra=options.panExtra;}
     else options.first=std::min(static_cast<size_t>(std::lower_bound(data.time.begin(),data.time.end(),anchor)-data.time.begin()),data.time.size()-1);
     setProjection(tail,true);
     if(hadCrosshair&&inspected>=options.first&&inspected<displayedEnd()){pinnedCrossBar=inspected;}else {crossVisible=false;pinnedCrossBar=SIZE_MAX;}
     if(selectedBar()>=changedFrom){legendDisplayBar=SIZE_MAX;std::fill(legendValueBars.begin(),legendValueBars.end(),SIZE_MAX);}
     refreshFinancialData(true,changedFrom);backgroundCache=calculateBackground(data,backgroundRules);backgroundPreview=false;redraw();
     if(crossVisible&&!chartPanels.empty())crossPoint.x=chartLeft+chartPanels.front()->getAbsOffsetX()+chartPanels.front()->getXCoor(static_cast<double>((inspected-options.first)/renderedStride));if(signalReportWindow&&IsWindowVisible(signalReportWindow))refreshSignalReport();
     return true;
    }
    // Recalculate derived studies and invalidate displayed values on every completed refresh.
    updateChannels(data);
    legendDisplayBar=SIZE_MAX;std::fill(legendValueBars.begin(),legendValueBars.end(),SIZE_MAX);
    refreshFinancialData(true,0);backgroundCache=calculateBackground(data,backgroundRules);backgroundPreview=false;
    setProjection(tail,true);redraw();
    if(signalReportWindow&&IsWindowVisible(signalReportWindow))refreshSignalReport();
    return true;
}
std::shared_ptr<CsvData> pendingProjection;
int polledMode=0;

void liveTick(bool startPoll=true){
 if(loadingFile||dragging||zoomDragging||verticalDragging||panPending)return;
 try{
  if(liveRequest.valid()){
   if(liveRequest.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)return;
   KillTimer(window,LiveResultTimer);auto incoming=liveRequest.get();
   if(liveMode&&pollGeneration==liveGeneration&&pollSource==currentFile&&pollConnection==preferences.databaseConnection){
    bool reconnected=liveRetrying;liveRetrying=false;const CsvData empty;
    const auto& tail=projectionMode && projectionMode==polledMode && pendingProjection?*pendingProjection:empty;
    if(!applyLiveBars(incoming,tail) && setProjection(tail,false))redraw();
    if(reconnected)SetWindowTextW(statusLabel,L"Live Mode connected; caught up to the latest available prices.");
   }
  }
  if(!liveMode||!databaseSource()){if(!liveRequest.valid())KillTimer(window,LiveTimer);return;}
  if(!startPoll)return;
  pollSource=currentFile;pollConnection=preferences.databaseConnection;pollGeneration=liveGeneration;
  int32_t id=std::stoi(currentFile.wstring().substr(9));int64_t from=static_cast<int64_t>(data.time.back());auto connection=pollConnection;
  polledMode=projectionMode;
  pendingProjection=std::make_shared<CsvData>();
  liveRequest=std::async(std::launch::async,[connection,id,from,mode=polledMode,tail=pendingProjection]{
   auto real=databasePrices(connection,id,from,INT64_MAX,0,true);
   if(mode && !real.time.empty())*tail=databasePrices(connection,id,static_cast<int64_t>(real.time.back()),INT64_MAX,0,true,mode);
   return real;
  });
  SetTimer(window,LiveResultTimer,100,nullptr);
 }catch(const std::exception& e){if(pollGeneration!=liveGeneration||pollSource!=currentFile||!liveMode)return;liveRetrying=true;auto message=L"Live Mode reconnecting (automatic retry): "+fromUtf8(e.what());SetWindowTextW(statusLabel,message.c_str());}
}
void loadDatabaseCollection(int32_t id,bool refresh=false){
 bool resumeLive=refresh && liveMode;
 stopLiveMode();
 auto totalStart=DatabaseClock::now();
 {
  LoadingIndicator indicator(L"Reading all database history and studies...");
  auto connection=preferences.databaseConnection;auto limit=databaseHistoryLimit;
  auto loaded=loadingTask([connection,id,limit]{return databasePrices(connection,id,INT64_MIN,INT64_MAX,limit);});
  CsvData tail;
  if(refresh && projectionMode)tail=loadingTask([&]{return databasePrices(connection,id,static_cast<int64_t>(loaded.time.back()),INT64_MAX,0,true,projectionMode);});
  auto chartStart=DatabaseClock::now();auto first=options.first;
  double anchor=data.time.empty()?0:data.time[std::min(first,data.time.size()-1)];bool atEnd=first+options.count>=data.time.size();auto active=options.activeStudy;
  saveStudies();data=std::move(loaded);currentFile=L"database:"+std::to_wstring(id)+L":"+std::to_wstring(limit);crossVisible=false;options.panExtra=0;pendingExtra=0;restoreStudies(!refresh);
  if(refresh&&!atEnd){auto position=std::lower_bound(data.time.begin(),data.time.end(),anchor);options.first=std::min(size_t(position-data.time.begin()),data.time.size()-1);}else options.first=data.time.size()>options.count?data.time.size()-options.count:0;
  if(refresh){options.activeStudy=active;setProjection(tail,true);}
  else {projectionMode=0;projectionView={};cachedProjection={};}
  restoreLiveMode(resumeLive);
  backgroundPreview=false;refreshLoadedCalculations(indicator);if(financialWindow)fillFinancialControls();redraw();SetWindowTextW(window,(L"FIGCharts - Study collection "+std::to_wstring(id)).c_str());if(!testing&&preferences.legend)showLegend();
  lastDatabasePerformance.chart=databaseSeconds(chartStart);lastDatabasePerformance.chartMeasured=true;
 }
 lastDatabasePerformance.total=databaseSeconds(totalStart);
 if(!testing&&preferences.showDatabasePerformance)MessageBoxW(window,lastDatabasePerformance.report().c_str(),L"Database load performance",MB_OK);
}

HWND databasePicker=nullptr;std::vector<DatabaseCollection> databaseChoices;
LRESULT CALLBACK databasePickerProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){try{if(msg>=WM_CTLCOLORMSGBOX&&msg<=WM_CTLCOLORSTATIC)return themedControl(wp);if(msg==WM_CLOSE){ShowWindow(h,SW_HIDE);return 0;}if(msg==WM_COMMAND&&(LOWORD(wp)==LoadDatabase||(LOWORD(wp)==DatabaseList&&HIWORD(wp)==LBN_DBLCLK))){int i=int(SendDlgItemMessage(h,DatabaseList,LB_GETCURSEL,0,0));if(i>=0&&size_t(i)<databaseChoices.size()){databaseHistoryLimit=0;loadDatabaseCollection(databaseChoices[i].id);ShowWindow(h,SW_HIDE);}return 0;}}catch(const std::exception& e){MessageBoxA(h,e.what(),"Database",MB_ICONERROR);}return DefWindowProcW(h,msg,wp,lp);}
void showSettings(bool focusTitle);
void showDatabase(){if(preferences.databaseConnection.empty()){showSettings(false);TabCtrl_SetCurSel(GetDlgItem(settingsWindow,SettingsTabs),1);settingsTab();SetFocus(GetDlgItem(settingsWindow,DatabaseConnection));return;}
{LoadingIndicator indicator(L"Reading enabled study collections...");auto connection=preferences.databaseConnection;databaseChoices=loadingTask([connection]{return databaseCollections(connection);});}
if(!databasePicker){WNDCLASSW wc{};wc.lpfnWndProc=databasePickerProc;wc.hInstance=GetModuleHandle(nullptr);wc.lpszClassName=L"FIGDatabasePicker";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=appBackground();RegisterClassW(&wc);databasePicker=CreateWindowW(wc.lpszClassName,L"Get prices from database - enabled study collections",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU,CW_USEDEFAULT,CW_USEDEFAULT,660,435,window,nullptr,wc.hInstance,nullptr);auto list=CreateWindowW(L"LISTBOX",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|WS_VSCROLL|LBS_NOTIFY|WS_TABSTOP,15,15,610,270,databasePicker,(HMENU)DatabaseList,nullptr,nullptr);SendMessage(list,WM_SETFONT,(WPARAM)font,TRUE);auto label=CreateWindowW(L"STATIC",L"History to load",WS_CHILD|WS_VISIBLE,15,300,140,24,databasePicker,nullptr,nullptr,nullptr);SendMessage(label,WM_SETFONT,(WPARAM)font,TRUE);
 auto history=CreateWindowW(L"COMBOBOX",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST,160,295,210,150,databasePicker,(HMENU)DatabaseHistory,nullptr,nullptr);SendMessage(history,WM_SETFONT,(WPARAM)font,TRUE);for(auto text:{L"All history"})SendMessageW(history,CB_ADDSTRING,0,(LPARAM)text);SendMessage(history,CB_SETCURSEL,0,0);
 auto note=CreateWindowW(L"STATIC",L"All history. Studies loaded from FIGS v1.",WS_CHILD|WS_VISIBLE,15,340,360,35,databasePicker,nullptr,nullptr,nullptr);SendMessage(note,WM_SETFONT,(WPARAM)font,TRUE);
 auto b=CreateWindowW(L"BUTTON",L"Load selected collection",WS_CHILD|WS_VISIBLE|WS_TABSTOP,385,345,240,30,databasePicker,(HMENU)LoadDatabase,nullptr,nullptr);SendMessage(b,WM_SETFONT,(WPARAM)font,TRUE);}
SendDlgItemMessage(databasePicker,DatabaseList,LB_RESETCONTENT,0,0);for(auto& c:databaseChoices)SendDlgItemMessageW(databasePicker,DatabaseList,LB_ADDSTRING,0,(LPARAM)c.label.c_str());SendDlgItemMessage(databasePicker,DatabaseList,LB_SETCURSEL,0,0);EnableWindow(GetDlgItem(databasePicker,LoadDatabase),!databaseChoices.empty());ShowWindow(databasePicker,SW_SHOW);SetForegroundWindow(databasePicker);if(databaseChoices.empty())MessageBoxW(databasePicker,L"No enabled study collections found.",L"Database",MB_OK);}

void refreshMenus() {
    syncToolbar();
    auto menu = GetMenu(window); if (!menu) return;
    CheckMenuItem(menu, EnableLegend, MF_BYCOMMAND | (preferences.legend ? MF_CHECKED : MF_UNCHECKED));
    for(int id:{NextSignal,PreviousSignal,SignalReport}) EnableMenuItem(menu,id,MF_BYCOMMAND|(financialResult.signals.empty()?MF_GRAYED:MF_ENABLED));
    const int chartCommands[]{Export, Refresh, CopyImage, ZoomAll, ZoomIn, ZoomOut, Latest, Goto, EnableLegend, DisableLegend, AddStudiesMenu, AddFinancial, BackgroundRulesMenu, EditSelected};
    for (int id : chartCommands) EnableMenuItem(menu, id, MF_BYCOMMAND | (data.time.empty() ? MF_GRAYED : MF_ENABLED));
}
void saveAppPreferences() {
    refreshMenus();
    if (!testing && !restoringWorkspace) try { writePreferences(preferenceFolder() / L"preferences.txt"); }
    catch (const std::exception&) { if (statusLabel) SetWindowTextW(statusLabel, L"Preferences applied but could not be saved."); }
}
void applyTheme() {
    themeDetails();
    themeMenu(GetMenu(window));DrawMenuBar(window);
    for (auto top : {window, legendWindow, gotoWindow, settingsWindow, databasePicker, studyPicker, financialWindow, backgroundWindow, signalReportWindow, studyLineWindow}) if (top) {
        themeTitleBar(top);
        // Keep native chart scrolling out of the custom scrollbar paint/input path.
        if(top!=window)themedScroll::attach(top);
        SetClassLongPtr(top, GCLP_HBRBACKGROUND, reinterpret_cast<LONG_PTR>(appBackground()));
        EnumChildWindows(top, [](HWND h, LPARAM) -> BOOL {
            SetWindowTheme(h, preferences.dark ? L"" : nullptr, preferences.dark ? L"" : nullptr);
            wchar_t name[32]{}; GetClassNameW(h, name, 32);
            if (_wcsicmp(name, L"Button") == 0) SetWindowSubclass(h, themedButtonProc, 10, 0);
            if(_wcsicmp(name,WC_TABCONTROLW)==0)SetWindowSubclass(h,themedTabProc,11,0);
            if(_wcsicmp(name,L"Edit")==0)padSingleLineEdit(h);
            if(_wcsicmp(name,WC_LISTVIEWW)==0 || _wcsicmp(name,WC_TREEVIEWW)==0 || _wcsicmp(name,L"ListBox")==0 || _wcsicmp(name,L"Edit")==0)themedScroll::attach(h);
            if(_wcsicmp(name,L"ComboBox")==0){COMBOBOXINFO info{sizeof(info)};if(GetComboBoxInfo(h,&info))themedScroll::attach(info.hwndList);}
            InvalidateRect(h, nullptr, TRUE); return TRUE;
        }, 0);
        RedrawWindow(top, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    if(backgroundTree) {TreeView_SetBkColor(backgroundTree,preferences.dark?RGB(24,32,43):RGB(255,255,255));TreeView_SetTextColor(backgroundTree,preferences.dark?RGB(220,228,239):RGB(38,50,68));TreeView_SetLineColor(backgroundTree,RGB(75,85,95));}
    for(auto list:{financialSummary,financialValues,financialSides,signalReportList}) if(list) {
        ListView_SetBkColor(list,appBackgroundColor());ListView_SetTextBkColor(list,appBackgroundColor());ListView_SetTextColor(list,appTextColor());
        SetWindowSubclass(ListView_GetHeader(list),legendHeaderProc,1,0);
    }
    if (legendStudies) {
        ListView_SetBkColor(legendStudies, appBackgroundColor()); ListView_SetTextBkColor(legendStudies, appBackgroundColor()); ListView_SetTextColor(legendStudies, appTextColor());
    }
}
constexpr int RecentWorkspaceFirst=2100;
HMENU workspaceOpenMenu=nullptr;
void rebuildRecentWorkspaceMenu(){
 if(!workspaceOpenMenu)return;while(GetMenuItemCount(workspaceOpenMenu)>0)DeleteMenu(workspaceOpenMenu,0,MF_BYPOSITION);
 AppendMenuW(workspaceOpenMenu,MF_STRING,LoadWorkspaceMenu,L"Browse...");AppendMenuW(workspaceOpenMenu,MF_SEPARATOR,0,nullptr);
 if(recentWorkspaces.empty())AppendMenuW(workspaceOpenMenu,MF_STRING|MF_GRAYED,0,L"No recent workspaces");
 for(size_t i=0;i<recentWorkspaces.size();++i){auto path=recentWorkspaces[i].wstring();for(size_t j=0;(j=path.find(L'&',j))!=std::wstring::npos;j+=2)path.insert(j,1,L'&');auto label=std::to_wstring(i+1)+L". "+path;AppendMenuW(workspaceOpenMenu,MF_STRING,RecentWorkspaceFirst+i,label.c_str());}
 themeMenu(workspaceOpenMenu,false);
}
HMENU buildMenu() {
    auto menu = CreateMenu();
    auto section = [&](const wchar_t* name) { auto popup = CreatePopupMenu(); AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(popup), name); return popup; };
    auto item = [](HMENU m, int id, const wchar_t* label) { AppendMenuW(m, MF_STRING, id, label); };
    auto file = section(L"&File"); item(file, OpenCsv, L"Open &CSV..."); item(file, OpenBinary, L"Open &binary..."); item(file, Open, L"Open data..."); item(file, OpenDatabase, L"Get prices from &database...");
    auto workspaces=CreatePopupMenu();AppendMenuW(file,MF_POPUP,reinterpret_cast<UINT_PTR>(workspaces),L"&Workspace");item(workspaces,NewWorkspaceMenu,L"New Workspace");AppendMenuW(workspaces,MF_SEPARATOR,0,nullptr);workspaceOpenMenu=CreatePopupMenu();if(!testing)readRecentWorkspaces();rebuildRecentWorkspaceMenu();AppendMenuW(workspaces,MF_POPUP,reinterpret_cast<UINT_PTR>(workspaceOpenMenu),L"Open Workspace");item(workspaces,SaveWorkspaceMenu,L"Save Workspace");item(workspaces,SaveWorkspaceAsMenu,L"Save Workspace As...");
    item(file, Export, L"Export &PNG..."); item(file, Refresh, L"&Refresh data"); AppendMenu(file, MF_SEPARATOR, 0, nullptr); item(file, ExitApp, L"E&xit");
    auto edit = section(L"&Edit"); item(edit, AddStudiesMenu, L"Add &Legend..."); item(edit, AddFinancial, L"Add &Financial Legend..."); item(edit, BackgroundRulesMenu, L"Background color rules..."); item(edit, CopyImage, L"&Copy chart image"); AppendMenu(edit, MF_SEPARATOR, 0, nullptr); item(edit, Settings, L"&Settings...");
    auto view = section(L"&View"); item(view, ZoomIn, L"Zoom &in"); item(view, ZoomOut, L"Zoom &out"); item(view, ZoomAll, L"Zoom &all");
    AppendMenu(view, MF_SEPARATOR, 0, nullptr);
    item(view, Latest, L"Go to &end"); item(view, Goto, L"Go to date/time...\tCtrl+G"); item(view, PreviousSignal, L"Go to Previous Signal"); item(view, NextSignal, L"Go to Next Signal"); AppendMenu(view, MF_SEPARATOR, 0, nullptr); item(view, EnableLegend, L"Enable legend"); item(view, DisableLegend, L"Disable legend");
    item(view,PropertiesDialogCommand,L"Study Properties");
    item(view, SignalReport, L"Signal performance report...");item(view,DatabasePerformance,L"Database load performance...");item(view,LiveMode,L"Live Mode");
    auto projected=CreatePopupMenu();AppendMenuW(view,MF_POPUP,reinterpret_cast<UINT_PTR>(projected),L"Projected prices and studies");
    for(int i=0;i<5;++i)item(projected,ProjectionFirst+i,projectionLabels[i]);
    auto help = section(L"&Help"); item(help, About, L"&About FIGCharts"); return menu;
}
std::wstring controlText(HWND parent, int id) {
    auto h = GetDlgItem(parent, id); int length = GetWindowTextLengthW(h); std::wstring text(length + 1, L'\0'); GetWindowTextW(h, text.data(), length + 1); text.resize(length); return text;
}
bool populatingDatabaseSettings=false;
std::wstring databaseDraftConnection;
void updateDatabaseConnectionDraft(HWND parent){
 if(populatingDatabaseSettings)return;
 databaseDraftConnection=databaseConnectionString(controlText(parent,DatabaseDsn),controlText(parent,DatabaseName),controlText(parent,DatabaseUser),controlText(parent,DatabasePassword));
 SetDlgItemTextW(parent,DatabaseConnection,maskedDatabaseConnection(databaseDraftConnection).c_str());
}
void refreshDatabaseDsns(HWND parent){
 auto selected=controlText(parent,DatabaseDsn);auto values=availableDatabaseDsns();populatingDatabaseSettings=true;SendDlgItemMessage(parent,DatabaseDsn,CB_RESETCONTENT,0,0);for(auto& value:values)SendDlgItemMessageW(parent,DatabaseDsn,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(value.c_str()));SetDlgItemTextW(parent,DatabaseDsn,selected.c_str());populatingDatabaseSettings=false;
}
LRESULT CALLBACK settingsProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (msg >= WM_CTLCOLORMSGBOX && msg <= WM_CTLCOLORSTATIC) return themedControl(wp);
        if (msg == WM_CLOSE) { ShowWindow(hwnd, SW_HIDE); return 0; }
        if(msg==WM_NOTIFY && reinterpret_cast<NMHDR*>(lp)->idFrom==SettingsTabs && reinterpret_cast<NMHDR*>(lp)->code==TCN_SELCHANGE){settingsTab();return 0;}
        if (msg == WM_COMMAND) {
            int id = LOWORD(wp);
            if(id==RefreshDsns){refreshDatabaseDsns(hwnd);return 0;}
            if(((id==DatabaseDsn)&&(HIWORD(wp)==CBN_EDITCHANGE||HIWORD(wp)==CBN_SELCHANGE))||((id==DatabaseName||id==DatabaseUser||id==DatabasePassword)&&HIWORD(wp)==EN_CHANGE)){
                if(id==DatabaseDsn&&HIWORD(wp)==CBN_SELCHANGE&&!populatingDatabaseSettings){auto combo=GetDlgItem(hwnd,id);int selection=int(SendMessage(combo,CB_GETCURSEL,0,0));wchar_t text[SQL_MAX_DSN_LENGTH+1]{};if(selection>=0){SendMessageW(combo,CB_GETLBTEXT,selection,reinterpret_cast<LPARAM>(text));populatingDatabaseSettings=true;SetWindowTextW(combo,text);populatingDatabaseSettings=false;}}
                updateDatabaseConnectionDraft(hwnd);return 0;
            }
            if(id==TestDatabase){LoadingIndicator indicator(L"Testing database connection...");auto connection=databaseDraftConnection;loadingTask([connection]{Database db(connection);db.query(L"SELECT 1");return true;});MessageBoxW(hwnd,L"Connection successful.",L"Database",MB_OK);return 0;}
            if(id==CsvExportBrowse){auto path=chooseSignalCsvPath();if(!path.empty())SetDlgItemTextW(hwnd,CsvExportPath,path.c_str());return 0;}
            if (id == ClosePreferences || id == IDCANCEL) { ShowWindow(hwnd, SW_HIDE); return 0; }
            if (id == ApplyPreferences || id == IDOK) {
                auto intervalText=controlText(hwnd,LivePollInterval);if(intervalText.empty()||intervalText.size()>5||intervalText.find_first_not_of(L"0123456789")!=std::wstring::npos)throw std::runtime_error("Polling interval must be a whole number from 1 to 86400 seconds.");
                int interval=std::stoi(intervalText);if(interval<1||interval>86400)throw std::runtime_error("Polling interval must be from 1 to 86400 seconds.");
                preferences.livePollSeconds=interval;
                if(liveMode)SetTimer(window,LiveTimer,livePollingMilliseconds(),nullptr);
                preferences.databaseConnection=databaseDraftConnection;
                preferences.showDatabasePerformance=SendDlgItemMessage(hwnd,ShowDatabasePerformance,BM_GETCHECK,0,0)==BST_CHECKED;
                signalCsvPath=controlText(hwnd,CsvExportPath);
                preferences.chartType = static_cast<int>(SendDlgItemMessage(hwnd, DefaultType, CB_GETCURSEL, 0, 0));
                preferences.dark = SendDlgItemMessage(hwnd, ThemeChoice, CB_GETCURSEL, 0, 0) == 1;
                int zone = static_cast<int>(SendDlgItemMessage(hwnd, TimeChoice, CB_GETCURSEL, 0, 0));
                preferences.timeMode = zone < 2 ? std::max(0, zone) : 2;
                preferences.zoneKey = zone >= 2 ? timeZones.at(zone - 2).TimeZoneKeyName : L"";
                preferences.title = utf8(controlText(hwnd, ChartTitle));
                preferences.legend = SendDlgItemMessage(hwnd, ShowLegendSetting, BM_GETCHECK, 0, 0) == BST_CHECKED;
                preferences.financialLegend = SendDlgItemMessage(hwnd, ShowFinancialLegendSetting, BM_GETCHECK, 0, 0) == BST_CHECKED;
                if(preferences.financialLegend && !data.time.empty()) showFinancial(); else if(financialWindow) ShowWindow(financialWindow,SW_HIDE);
                options.type = static_cast<ChartType>(preferences.chartType);
                crossVisible = false; if (preferences.legend) showLegend(); else if (legendWindow) ShowWindow(legendWindow, SW_HIDE);
                applyTheme(); redraw(); saveAppPreferences(); return 0;
            }

        }
    } catch (const std::exception& e) { MessageBoxA(hwnd, e.what(), "FIGCharts settings", MB_ICONERROR); }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void showSettings(bool focusTitle = false) {
    if (!settingsWindow) {
        WNDCLASSW wc{}; wc.lpfnWndProc = settingsProc; wc.hInstance = GetModuleHandle(nullptr); wc.lpszClassName = L"FIGChartsSettings"; wc.hCursor = LoadCursor(nullptr, IDC_ARROW); wc.hbrBackground = appBackground(); RegisterClassW(&wc);
        constexpr DWORD settingsStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
        RECT bounds{0, 0, 684, 415};
        AdjustWindowRectEx(&bounds, settingsStyle, FALSE, WS_EX_DLGMODALFRAME);
        settingsWindow = CreateWindowExW(WS_EX_DLGMODALFRAME, wc.lpszClassName, L"FIGCharts - Settings", settingsStyle, CW_USEDEFAULT, CW_USEDEFAULT, bounds.right - bounds.left, bounds.bottom - bounds.top, window, nullptr, wc.hInstance, nullptr);
        auto child = [&](const wchar_t* type, const wchar_t* label, int id, int x, int y, int w, int h, DWORD style = 0) {
            auto c = CreateWindowW(type, label, WS_CHILD | WS_VISIBLE | style, x, y+40, w, h, settingsWindow, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
            SendMessage(c, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);if(id!=ApplyPreferences&&id!=ClosePreferences)generalSettings.push_back(c);return c;
        };
        auto combo = [&](int id, int y, std::initializer_list<const wchar_t*> values) {
            auto c = child(L"COMBOBOX", L"", id, 185, y, 460, 300, CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
            for (auto value : values) SendMessageW(c, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(value)); return c;
        };
        child(L"STATIC", L"Default chart type", 0, 20, 25, 160, 24); combo(DefaultType, 20, {L"OHLC", L"Candlestick", L"Close line"});
        child(L"STATIC", L"Theme", 0, 20, 65, 160, 24); combo(ThemeChoice, 60, {L"Light", L"Dark"});
        child(L"STATIC", L"Date/time zone", 0, 20, 105, 160, 24); auto zones = combo(TimeChoice, 100, {L"UTC", L"Local computer time"});
        for (auto& z : timeZones) SendMessageW(zones, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(z.TimeZoneKeyName));
        child(L"BUTTON", L"Show legend", ShowLegendSetting, 185, 140, 160, 25, BS_AUTOCHECKBOX | WS_TABSTOP);
        child(L"BUTTON", L"Show Financial Legend", ShowFinancialLegendSetting, 365, 140, 260, 25, BS_AUTOCHECKBOX | WS_TABSTOP);
        child(L"STATIC", L"Chart title", 0, 20, 185, 160, 24); child(L"EDIT", L"", ChartTitle, 185, 180, 460, 26, WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP);
        child(L"STATIC", L"Save chart configurations using File > Workspace.\nGo To uses the selected time zone.", 0, 20, 225, 630, 40);
        child(L"STATIC",L"Signal report CSV",0,20,275,160,24);
        child(L"EDIT",L"",CsvExportPath,185,270,360,26,WS_BORDER|ES_AUTOHSCROLL|ES_READONLY);
        child(L"BUTTON",L"Change...",CsvExportBrowse,555,270,90,26,WS_TABSTOP);
        auto tabs=CreateWindowW(WC_TABCONTROLW,L"",WS_CHILD|WS_VISIBLE,10,5,660,32,settingsWindow,(HMENU)SettingsTabs,nullptr,nullptr);SendMessage(tabs,WM_SETFONT,(WPARAM)font,TRUE);TCITEMW item{};item.mask=TCIF_TEXT;item.pszText=(wchar_t*)L"General";TabCtrl_InsertItem(tabs,0,&item);item.pszText=(wchar_t*)L"Database";TabCtrl_InsertItem(tabs,1,&item);item.pszText=(wchar_t*)L"Live Mode";TabCtrl_InsertItem(tabs,2,&item);
        size_t start=generalSettings.size();
        child(L"STATIC",L"ODBC data source (DSN)",0,20,15,165,24);child(L"COMBOBOX",L"",DatabaseDsn,185,10,360,180,CBS_DROPDOWN|WS_VSCROLL|WS_TABSTOP);child(L"BUTTON",L"Refresh",RefreshDsns,555,10,90,28,WS_TABSTOP);
        child(L"STATIC",L"Database",0,20,55,160,24);child(L"EDIT",L"",DatabaseName,185,50,460,28,WS_BORDER|ES_AUTOHSCROLL|WS_TABSTOP);
        child(L"STATIC",L"Username",0,20,95,160,24);child(L"EDIT",L"",DatabaseUser,185,90,460,28,WS_BORDER|ES_AUTOHSCROLL|WS_TABSTOP);
        child(L"STATIC",L"Password",0,20,135,160,24);child(L"EDIT",L"",DatabasePassword,185,130,460,28,WS_BORDER|ES_AUTOHSCROLL|ES_PASSWORD|WS_TABSTOP);
        child(L"BUTTON",L"Test connection",TestDatabase,185,170,170,30,WS_TABSTOP);
        child(L"STATIC",L"Connection string",0,20,215,160,24);child(L"EDIT",L"",DatabaseConnection,185,210,460,28,WS_BORDER|ES_AUTOHSCROLL|ES_READONLY);
        child(L"STATIC",L"Choose a 64-bit user/system DSN. Database may be left blank to use its default.",0,20,250,625,25);
        child(L"BUTTON",L"Show performance report after database load / refresh",ShowDatabasePerformance,20,280,625,26,BS_AUTOCHECKBOX|WS_TABSTOP);
        databaseSettings.assign(generalSettings.begin()+start,generalSettings.end());generalSettings.resize(start);
        start=generalSettings.size();
        child(L"STATIC",L"Polling interval (seconds)",0,20,25,230,24);child(L"EDIT",L"1",LivePollInterval,260,20,110,28,WS_BORDER|ES_NUMBER|ES_AUTOHSCROLL|WS_TABSTOP);
        child(L"STATIC",L"Whole seconds, from 1 to 86400. Default: 1 second.",0,20,65,625,26);
        
        child(L"STATIC",L"Choose a scenario under View > Projected prices and studies. Off is the default.",0,20,150,625,45);
        liveSettings.assign(generalSettings.begin()+start,generalSettings.end());generalSettings.resize(start);
        child(L"BUTTON", L"Apply settings", ApplyPreferences, 395, 325, 120, 30, BS_DEFPUSHBUTTON | WS_TABSTOP);
        child(L"BUTTON", L"Close", ClosePreferences, 525, 325, 120, 30, WS_TABSTOP);
    }
    SetDlgItemTextW(settingsWindow,LivePollInterval,std::to_wstring(preferences.livePollSeconds).c_str());
    SendDlgItemMessage(settingsWindow,ShowDatabasePerformance,BM_SETCHECK,preferences.showDatabasePerformance?BST_CHECKED:BST_UNCHECKED,0);
    populatingDatabaseSettings=true;databaseDraftConnection=preferences.databaseConnection;auto fields=odbcFields(databaseDraftConnection);
    SetDlgItemTextW(settingsWindow,DatabaseDsn,fields.contains(L"DSN")?fields[L"DSN"].c_str():L"FIGAutoTrader");
    SetDlgItemTextW(settingsWindow,DatabaseName,fields.contains(L"DATABASE")?fields[L"DATABASE"].c_str():fields[L"INITIAL CATALOG"].c_str());
    SetDlgItemTextW(settingsWindow,DatabaseUser,fields.contains(L"UID")?fields[L"UID"].c_str():fields[L"USER ID"].c_str());
    SetDlgItemTextW(settingsWindow,DatabasePassword,fields.contains(L"PWD")?fields[L"PWD"].c_str():fields[L"PASSWORD"].c_str());
    SetDlgItemTextW(settingsWindow,DatabaseConnection,maskedDatabaseConnection(databaseDraftConnection).c_str());populatingDatabaseSettings=false;
    refreshDatabaseDsns(settingsWindow);if(focusTitle)TabCtrl_SetCurSel(GetDlgItem(settingsWindow,SettingsTabs),0);settingsTab();
    SendDlgItemMessage(settingsWindow, DefaultType, CB_SETCURSEL, preferences.chartType, 0);
    SetDlgItemTextW(settingsWindow,CsvExportPath,signalCsvPath.c_str());
    SendDlgItemMessage(settingsWindow, ThemeChoice, CB_SETCURSEL, preferences.dark ? 1 : 0, 0);
    SendDlgItemMessage(settingsWindow, ShowFinancialLegendSetting, BM_SETCHECK, preferences.financialLegend ? BST_CHECKED : BST_UNCHECKED, 0);
    int zone = preferences.timeMode;
    if (zone == 2) { zone = 0; for (size_t i = 0; i < timeZones.size(); ++i) if (preferences.zoneKey == timeZones[i].TimeZoneKeyName) zone = static_cast<int>(i + 2); }
    SendDlgItemMessage(settingsWindow, TimeChoice, CB_SETCURSEL, zone, 0);
    SendDlgItemMessage(settingsWindow, ShowLegendSetting, BM_SETCHECK, preferences.legend ? BST_CHECKED : BST_UNCHECKED, 0);
    SetDlgItemTextW(settingsWindow, ChartTitle, fromUtf8(preferences.title).c_str());
    applyTheme();
    if (!testing && !restoringWorkspace) { ShowWindow(settingsWindow, SW_SHOW); SetForegroundWindow(settingsWindow); SetFocus(GetDlgItem(settingsWindow, focusTitle ? ChartTitle : DefaultType)); }
}
void goToSignal(size_t target) {
    if(target>=data.time.size())return;
    options.panExtra=0;pendingExtra=0;
    if(renderedStride>1) options.count=std::min(size_t(200),data.time.size());
    size_t visible=std::min(options.count,data.time.size());options.first=std::min(target>visible/2?target-visible/2:0,data.time.size()-visible);
    pinnedCrossBar=target;
    signalNavigationBar=target;signalNavigationFirst=options.first;signalNavigationCount=options.count;crossVisible=false;redraw();
    if(!chartPanels.empty()) {auto p=chartPanels.front();auto r=panelRect(p);crossPoint={chartLeft+p->getAbsOffsetX()+p->getXCoor(static_cast<double>((target-options.first)/renderedStride)),(r.top+r.bottom)/2};crossVisible=true;}
    updateLegend();invalidateChart();
}
#include "SignalReport.h"
void navigateSignal(bool forward) {
    if(financialResult.signals.empty() || data.time.empty()) {SetWindowTextW(statusLabel,L"Set up a financial SIDE study first.");return;}
    bool anchored=signalNavigationBar<data.time.size() && signalNavigationFirst==options.first && signalNavigationCount==options.count;
    size_t anchor=anchored?signalNavigationBar:crossVisible?selectedBar():std::min(data.time.size()-1,options.first+std::min(options.count,data.time.size()-options.first)/2);
    auto text=signalFilterText();const wchar_t* start=text.c_str();while(iswspace(*start))++start;
    double filter=0;bool filtered=*start!=0;
    if(filtered){wchar_t* end=nullptr;filter=wcstod(start,&end);while(end && iswspace(*end))++end;
        if(end==start || !end || *end || !validSide(filter) || sideKey(filter)==0){SetWindowTextW(statusLabel,L"Enter a nonzero numeric SIDE, or clear the filter.");return;}}
    std::wstring prefix=start;while(!prefix.empty() && iswspace(prefix.back()))prefix.pop_back();
    if(!prefix.empty() && prefix.front()==L'+')prefix.erase(0,1);
    size_t target=financialResult.signalFrom(anchor,forward,financialConfig.sides,nullptr,utf8(prefix));
    if(target>=data.time.size()) {SetWindowTextW(statusLabel,filtered?L"No matching enabled signal in this direction.":forward?L"No next enabled signal.":L"No previous enabled signal.");return;}
    goToSignal(target);
}
// Packed 24-bit DIB is supported by image editors and document/chat paste targets.
HGLOBAL chartClipboardDib() {
    if(!chartPixels) throw std::runtime_error("Open a chart before copying its image.");
    BITMAP source{};if(!GetObject(chartPixels,sizeof(source),&source) || source.bmWidth<=0 || source.bmHeight<=0) throw std::runtime_error("Could not read chart image.");
    size_t stride=(static_cast<size_t>(source.bmWidth)*3+3)&~size_t(3),bytes=stride*source.bmHeight;
    if(bytes>MAXDWORD) throw std::runtime_error("Chart image is too large for the clipboard.");
    auto memory=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,sizeof(BITMAPINFOHEADER)+bytes);
    if(!memory)throw std::runtime_error("Could not allocate clipboard image.");
    auto header=static_cast<BITMAPINFOHEADER*>(GlobalLock(memory));
    if(!header){GlobalFree(memory);throw std::runtime_error("Could not access clipboard image.");}
    header->biSize=sizeof(*header);header->biWidth=source.bmWidth;header->biHeight=source.bmHeight;header->biPlanes=1;header->biBitCount=24;header->biCompression=BI_RGB;header->biSizeImage=static_cast<DWORD>(bytes);
    auto dc=GetDC(window);int lines=GetDIBits(dc,chartPixels,0,source.bmHeight,header+1,reinterpret_cast<BITMAPINFO*>(header),DIB_RGB_COLORS);ReleaseDC(window,dc);GlobalUnlock(memory);
    if(lines!=source.bmHeight){GlobalFree(memory);throw std::runtime_error("Could not convert chart image for the clipboard.");}
    return memory;
}
bool menuCommand(int id) {
    if(id>=ProjectionFirst && id<ProjectionFirst+5){
        if(!databaseSource())return true;
        int mode=id-ProjectionFirst;
        CsvData tail;
        if(mode)tail=loadingTask([&]{return databasePrices(preferences.databaseConnection,std::stoi(currentFile.wstring().substr(9)),static_cast<int64_t>(data.time.back()),INT64_MAX,0,true,mode);});
        projectionMode=mode;cachedProjection={};projectionView={};usingPreviousProjection=false;setProjection(tail,true);redraw();return true;
    }
    if(id>=RecentWorkspaceFirst&&id<RecentWorkspaceFirst+10){auto index=static_cast<size_t>(id-RecentWorkspaceFirst);if(index<recentWorkspaces.size()){auto path=recentWorkspaces[index];if(confirmWorkspaceSave())loadWorkspaceOrNew(path);}return true;}
    if(id==ZoomAll || id==ZoomIn || id==ZoomOut || id==Latest){options.panExtra=0;pendingExtra=0;}
    switch (id) {
    case SignalReport: showSignalReport(); return true;
    case NewWorkspaceMenu: if(confirmWorkspaceSave())newWorkspace();return true;
    case LoadWorkspaceMenu: {if(!confirmWorkspaceSave())return true;auto path=chooseWorkspace(false);if(!path.empty())loadWorkspaceOrNew(path);return true;}
    case SaveWorkspaceMenu: saveWorkspace();return true;
    case SaveWorkspaceAsMenu: saveWorkspace(true);return true;
    case NextSignal: navigateSignal(true); return true;
    case PreviousSignal: navigateSignal(false); return true;
    case OpenCsv: case OpenBinary: { auto path = choose(false, id == OpenCsv ? 3 : 2); if (!path.empty()) load(path); return true; }
    case LiveMode: if(databaseSource()){restoreLiveMode(!liveMode);syncToolbar();}return true;
    case DatabasePerformance: MessageBoxW(window,lastDatabasePerformance.report().c_str(),L"Database load performance",MB_OK);return true;
    case OpenDatabase: showDatabase();return true;
    case Refresh: if(currentFile.wstring().starts_with(L"database:")){auto source=currentFile.wstring();databaseHistoryLimit=0;loadDatabaseCollection(std::stoi(source.substr(9)),true);return true;} if (!currentFile.empty()) { auto first = options.first;auto active=options.activeStudy;saveStudies(); load(currentFile,false);options.activeStudy=active; options.first = std::min(first, data.time.size() > options.count ? data.time.size() - options.count : 0); redraw(); } return true;
    case ExitApp: SendMessage(window, WM_CLOSE, 0, 0); return true;
    case About: MessageBoxW(window, L"FIGCharts\nFinancial charts for FIGSignalCpp reports\n\nCSV and FIGDATA v1/v2 support\nTyped JSON per-bar details\nPowered by ChartDirector", L"About FIGCharts", MB_OK); return true;
    case Settings: showSettings(); return true;
    case AddTitle: showSettings(true); return true;
    case BackgroundRulesMenu: showBackgroundRules(); return true;
    case AddFinancial: showFinancial(); return true;
    case AddStudiesMenu: showLegend(); return true;
    case EditSelected: showLegend(); SetForegroundWindow(legendWindow); SetFocus(legendStudies); if (legendSelection() >= 0) beginCellEdit(legendSelection(), LineColumn); return true;
    case ZoomAll: if (!data.time.empty()) { options.first = 0; options.count = data.time.size(); crossVisible = false; redraw(); } return true;
    case IncreasePriceWidth: options.priceWidth=std::min(6,options.priceWidth+1);redraw();return true;
    case DecreasePriceWidth: options.priceWidth=std::max(1,options.priceWidth-1);redraw();return true;
    case PropertiesDialogCommand: setDetailsEnabled(!detailsEnabled);return true;
    case EnableLegend: showLegend(); return true;
    case DisableLegend: if (legendWindow) ShowWindow(legendWindow, SW_HIDE); preferences.legend = false; saveAppPreferences(); return true;
    case CopyImage: {
        auto image=chartClipboardDib();
        if(!OpenClipboard(window)){GlobalFree(image);throw std::runtime_error("Clipboard is busy. Try again.");}
        bool success=EmptyClipboard() && SetClipboardData(CF_DIB,image)!=nullptr;CloseClipboard();
        if(!success){GlobalFree(image);throw std::runtime_error("Could not put chart image on clipboard.");}
        SetWindowTextW(statusLabel,L"Chart image copied to clipboard.");return true;
    }
    }
    return false;
}







