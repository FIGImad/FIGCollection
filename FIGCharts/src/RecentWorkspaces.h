#pragma once
#include <windows.h>
#include <filesystem>
#include <vector>
#include <string>
#pragma comment(lib,"advapi32.lib")
namespace figcharts {
inline std::vector<std::filesystem::path> recentWorkspaces;
inline constexpr wchar_t RecentWorkspaceKey[]=L"Software\\FIGCharts";
inline void promoteRecentWorkspace(std::vector<std::filesystem::path>& paths,const std::filesystem::path& path){
 if(path.empty())return; // Unsaved workspaces have no recent-file entry.
 auto full=std::filesystem::absolute(path).lexically_normal();
 std::erase_if(paths,[&](const auto& old){return _wcsicmp(old.c_str(),full.c_str())==0;});paths.insert(paths.begin(),full);if(paths.size()>10)paths.resize(10);
}
inline void readRecentWorkspaces(){
 recentWorkspaces.clear();DWORD type=0,bytes=0;
 if(RegGetValueW(HKEY_CURRENT_USER,RecentWorkspaceKey,L"RecentWorkspaces",RRF_RT_REG_MULTI_SZ,&type,nullptr,&bytes)!=ERROR_SUCCESS||bytes>1024*1024||bytes%sizeof(wchar_t))return;
 std::vector<wchar_t> buffer(bytes/sizeof(wchar_t)+2,0);
 if(RegGetValueW(HKEY_CURRENT_USER,RecentWorkspaceKey,L"RecentWorkspaces",RRF_RT_REG_MULTI_SZ,&type,buffer.data(),&bytes)!=ERROR_SUCCESS)return;
 for(size_t pos=0;pos<buffer.size()&&buffer[pos]&&recentWorkspaces.size()<10;){std::wstring path=buffer.data()+pos;pos+=path.size()+1;recentWorkspaces.emplace_back(path);}
}
inline bool writeRecentWorkspaces(){
 std::vector<wchar_t> buffer;for(auto& path:recentWorkspaces){auto text=path.wstring();buffer.insert(buffer.end(),text.begin(),text.end());buffer.push_back(0);}buffer.push_back(0);if(buffer.size()==1)buffer.push_back(0);
 HKEY key=nullptr;if(RegCreateKeyExW(HKEY_CURRENT_USER,RecentWorkspaceKey,0,nullptr,0,KEY_SET_VALUE,nullptr,&key,nullptr)!=ERROR_SUCCESS)return false;
 auto result=RegSetValueExW(key,L"RecentWorkspaces",0,REG_MULTI_SZ,reinterpret_cast<const BYTE*>(buffer.data()),static_cast<DWORD>(buffer.size()*sizeof(wchar_t)));RegCloseKey(key);return result==ERROR_SUCCESS;
}
}

