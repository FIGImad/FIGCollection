#pragma once
namespace figcharts {
inline void testStudyCodec(){
 if(databaseHistoryQuery(10000).find(L"TOP (10000)")==std::wstring::npos||databaseHistoryQuery(10000).find(L"ORDER BY RawTime DESC")==std::wstring::npos||databaseHistoryQuery(0).find(L"TOP")!=std::wstring::npos)throw std::runtime_error("Database history query regression.");
 if(databaseHistoryQuery(0).find(L"Volume,Studies FROM")==std::wstring::npos||databaseHistoryQuery(0).find(L"StudiesOverride")!=std::wstring::npos)throw std::runtime_error("Database query must fetch only Studies.");
 {auto connection=databaseConnectionString(L"FIGAutoTrader",L"FIGMarketLive",L"demo",L"test;pass}word");auto fields=odbcFields(connection);if(fields[L"DSN"]!=L"FIGAutoTrader"||fields[L"DATABASE"]!=L"FIGMarketLive"||fields[L"UID"]!=L"demo"||fields[L"PWD"]!=L"test;pass}word"||maskedDatabaseConnection(connection).find(L"test;pass")!=std::wstring::npos)throw std::runtime_error("ODBC builder escaping/masking regression.");}
 using Bytes=std::vector<unsigned char>;auto require=[](bool ok){if(!ok)throw std::runtime_error("FIGS regression failed.");};
 Bytes empty{'F','I','G','S',1,0,0,0,0,0};require(decodeFIGS(empty).empty());
 auto word=[](Bytes& b,uint64_t v,int n){for(int i=0;i<n;++i)b.push_back(static_cast<unsigned char>(v>>(8*i)));};
 auto entry=[&](Bytes& b,const std::string& name,int tag){word(b,name.size(),4);b.insert(b.end(),name.begin(),name.end());b.push_back(static_cast<unsigned char>(tag));};
 auto bad=[&](const Bytes& b){bool rejected=false;try{decodeFIGS(b);}catch(const std::exception&){rejected=true;}require(rejected);rejected=false;try{NumericStudyDecoder decoder;decoder.decode(b);}catch(const std::exception&){rejected=true;}require(rejected);};
 Bytes all=empty;all[6]=8;
 entry(all,"null",0);entry(all,"double",1);word(all,std::bit_cast<uint64_t>(1.25),8);
 entry(all,"decimal",2);word(all,125,4);word(all,0,4);word(all,0,4);word(all,0x80020000,4);
 entry(all,"int64",3);word(all,uint64_t(-42LL),8);entry(all,"bool",4);word(all,1,1);
 entry(all,"string",5);word(all,3,4);all.insert(all.end(),{'a',0,'b'});
 entry(all,"int32",6);word(all,uint32_t(-7),4);entry(all,"single",7);word(all,std::bit_cast<uint32_t>(2.5f),4);
 auto values=decodeFIGS(all);require(values.size()==8&&studyNumber(values.at("decimal"))==-1.25&&std::get<std::string>(values.at("string")).size()==3&&std::get<int64_t>(values.at("int64"))==-42);
 NumericStudyDecoder fast;CsvData numeric;std::unordered_map<std::string,size_t> columns;
 fast.decode(all);fast.appendTo(numeric,columns,0);
 for(auto& series:numeric.studies){double expected=studyNumber(values.at(series.name));require(series.values[0]==expected||(std::isnan(series.values[0])&&std::isnan(expected)));}
 // Same schema, then a reordered/changed schema, with missing values and null overrides.
 for(auto& series:numeric.studies)series.values.push_back(NAN);fast.decode(all);fast.appendTo(numeric,columns,1);
 Bytes changed=empty;changed[6]=2;entry(changed,"single",0);entry(changed,"new",6);word(changed,77,4);
 for(auto& series:numeric.studies)series.values.push_back(NAN);fast.decode(changed);fast.appendTo(numeric,columns,2);
 require(std::isnan(numeric.studies[columns.at("single")].values[2])&&numeric.studies[columns.at("new")].values[2]==77&&std::isnan(numeric.studies[columns.at("new")].values[0]));
 NumericStudyDecoder overrideDecoder;overrideDecoder.decode(changed);overrideDecoder.appendTo(numeric,columns,1);require(std::isnan(numeric.studies[columns.at("single")].values[1]));
 auto overrides=empty;overrides[6]=1;entry(overrides,"double",0);for(auto& [name,v]:decodeFIGS(overrides))values.insert_or_assign(name,v);require(std::holds_alternative<std::monostate>(values.at("double")));
 for(size_t i=0;i<all.size();++i)bad(Bytes(all.begin(),all.begin()+i));
 auto b=empty;b[0]=0;bad(b);b=empty;b[4]=2;bad(b);b=empty;b.push_back(0);bad(b);b=empty;b[6]=0xff;b[7]=0xff;b[8]=0xff;b[9]=0xff;bad(b);
 b=empty;b[6]=2;entry(b,"x",0);entry(b,"x",0);bad(b);
 b=empty;b[6]=1;entry(b,std::string("\xc0\xaf",2),0);bad(b);
 b=empty;b[6]=1;entry(b,"x",99);bad(b);b=empty;b[6]=1;entry(b,"x",4);b.push_back(2);bad(b);
 b=empty;b[6]=1;entry(b,"x",2);word(b,0,8);word(b,0,4);word(b,1,4);bad(b);
 b=empty;b[6]=1;entry(b,"x",2);word(b,0,8);word(b,0,4);word(b,29<<16,4);bad(b);
 bad(Bytes(16*1024*1024+1,0));
}
inline void testDatabaseTail(){
 auto require=[](bool ok){if(!ok)throw std::runtime_error("Live database tail regression.");};
 CsvData data;data.time={10,20};data.open={1,2};data.high={3,4};data.low={0,1};data.close={2,3};data.volume={10,20};data.studies={{"A",{1,2}},{"B",{3,4}}};
 CsvData next;next.time={20,30};next.open={2,3};next.high={4,5};next.low={1,2};next.close={3.5,4};next.volume={25,30};next.studies={{"A",{NAN,7}},{"New",{9,10}}};
 require(mergeDatabaseTail(data,next));require(data.time==std::vector<double>({10,20,30})&&data.close[1]==3.5&&data.volume[1]==25&&std::isnan(data.studies[0].values[1])&&data.studies[0].values[2]==7&&std::isnan(data.studies[1].values[1])&&std::isnan(data.studies[2].values[0]));
 require(!mergeDatabaseTail(data,next));require(!mergeDatabaseTail(data,CsvData{}));
 next.time={40};next.open={3};next.high={5};next.low={2};next.close={4};next.volume={40};next.studies={{"A",{8}}};require(mergeDatabaseTail(data,next));require(data.time.size()==4&&data.time[2]==30&&data.time[3]==40);
 // A long pause/disconnection returns the prior last bar plus ALL newer rows.
 CsvData catchup;for(int i=0;i<=5000;++i){catchup.time.push_back(40+i*60);catchup.open.push_back(3);catchup.high.push_back(5);catchup.low.push_back(2);catchup.close.push_back(4);catchup.volume.push_back(100+i);}catchup.studies={{"A",std::vector<double>(5001,9)}};
 require(mergeDatabaseTail(data,catchup));require(data.time.size()==5004&&data.time[3]==40&&data.volume[3]==100&&data.time.back()==300040&&data.studies[0].values.back()==9);require(!mergeDatabaseTail(data,catchup));
 std::vector<std::filesystem::path> recent;for(int i=0;i<12;++i)promoteRecentWorkspace(recent,L"test"+std::to_wstring(i)+L".figworkspace");require(recent.size()==10&&recent.front().filename()==L"test11.figworkspace");promoteRecentWorkspace(recent,L"TEST5.figworkspace");require(recent.size()==10&&recent.front().filename()==L"TEST5.figworkspace");
}
inline void benchmarkStudyDecode(const std::filesystem::path& output){
 std::vector<unsigned char> payload{'F','I','G','S',1,0,64,0,0,0};
 auto word=[&](uint64_t v,int n){for(int i=0;i<n;++i)payload.push_back(static_cast<unsigned char>(v>>(8*i)));};
 for(int i=0;i<64;++i){auto name="Study_Collection_Output_"+std::to_string(i);word(name.size(),4);payload.insert(payload.end(),name.begin(),name.end());payload.push_back(1);word(std::bit_cast<uint64_t>(i+0.25),8);}
 auto run=[&](bool fast){
  CsvData data;std::unordered_map<std::string,size_t> columns;NumericStudyDecoder decoder;
  auto start=std::chrono::steady_clock::now();
  for(size_t row=0;row<50000;++row){for(auto& s:data.studies)s.values.push_back(NAN);
   if(fast){decoder.decode(payload);decoder.appendTo(data,columns,row);}
   else {for(auto& [name,value]:decodeFIGS(payload)){auto found=columns.find(name);if(found==columns.end()){auto index=data.studies.size();columns.emplace(name,index);data.studies.push_back({name,std::vector<double>(row+1,NAN)});found=columns.find(name);}data.studies[found->second].values[row]=studyNumber(value);}}
  }
  auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();double checksum=0;for(auto& s:data.studies)for(auto v:s.values)checksum+=v;return std::pair{ms,checksum};
 };
 auto old=run(false),fast=run(true);if(old.second!=fast.second)throw std::runtime_error("Decoder benchmark values differ.");
 std::ofstream report(output);report<<"Synthetic benchmark: 50,000 bars x 64 numeric studies (no SQL/network)\nDictionary path ms: "<<old.first<<"\nReusable path ms: "<<fast.first<<"\nSpeedup: "<<old.first/fast.first<<"x\nMatching checksum: "<<fast.second<<'\n';
}

}
