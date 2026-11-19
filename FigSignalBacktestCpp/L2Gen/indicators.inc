struct StudyCycleDir final : Node {
    using Node::Node;
    struct State {
        double cycleDir=1;
        double cycleLow=NAN;
        double cycleHigh=NAN;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=1) return;

            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;

            auto cUB = c.read(input[0],0.0);
            auto cLB = c.read(input[1],0.0);
            auto cMID = c.read(input[2],0.0);
            auto pCycleDir = pParam.cycleDir;
            auto pCycleHigh = pParam.cycleHigh;
            auto pCycleLow = pParam.cycleLow;
            cParam.cycleDir = pCycleDir;
            cParam.cycleHigh = pCycleHigh;
            cParam.cycleLow = pCycleLow;

            if (bars < 3 || cUB == 0.0 || cLB == 0.0 || cMID == 0.0)
            {
                cParam.cycleDir = 1;
                cParam.cycleHigh = cHigh;
                cParam.cycleLow = cLow;
                out(0,cParam.cycleDir);
                out(1,cParam.cycleHigh);
                out(2,cParam.cycleLow);
                return;
            }

            
            auto cond1 = cParam.cycleDir == 1 && cHigh >= cUB && (pClose > cMID || cClose > cMID);
            auto cond2 = cParam.cycleDir == -1 && cLow <= cLB && (pClose < cMID || cClose < cMID);
            cParam.cycleDir = (cond1 || cond2) ? -cParam.cycleDir : cParam.cycleDir;

            if (cParam.cycleDir == -1)  
            {
                cParam.cycleHigh = cHigh > pCycleHigh ? cHigh : pCycleHigh;
                if ((cParam.cycleHigh > pCycleHigh) || (cParam.cycleHigh == pCycleHigh && cLow < pCycleLow))
                {
                    cParam.cycleLow = cLow;
                }
            }
            else if (cParam.cycleDir == 1)  
            {
                cParam.cycleLow = cLow < pCycleLow ? cLow : pCycleLow;
                if ((cParam.cycleLow < pCycleLow) || (cParam.cycleLow == pCycleLow && cHigh > pCycleHigh))
                {
                    cParam.cycleHigh = cHigh;
                }
            }

            if (cParam.cycleDir != pCycleDir)  
            {
                cParam.cycleHigh = cHigh;
                cParam.cycleLow = cLow;
            }

            out(0,cParam.cycleDir);
            out(1,cParam.cycleHigh);
            out(2,cParam.cycleLow);
        }
};
struct StudyCrossSEMMA final : Node {
    using Node::Node;
    struct State {
        double SEMMA_Cross=0;
        double SEMMA_Confirm_L=0;
        double SEMMA_Support=0;
        double SEMMA_Resistance=0;
        double SEMUB_Support=0;
        double MAC=0;
        double MAC_Pivot_Trend=1;
        double MAC_SupRes=0;
        double ATH=0;
        double ATL=0;
        double lowestLow=0;
        double HighestHigh=0;
    } cParam,pParam,ppParam;
void support(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            
            
            
            
            
            
            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;


            auto SEMC = c.read(input[0],NAN);
            auto MAC = c.read(input[1],NAN);
            auto pMAC = p.read(input[1],NAN);
            auto ppMAC = pp.read(input[1],NAN);
            auto UBC = c.read(input[2],NAN);
            auto LBC = c.read(input[3],NAN);
            auto CUBLBDir2 = c.read(input[4],0);


            auto MAC_SupRes = cParam.MAC_SupRes == 0 ? cHigh : cParam.MAC_SupRes;
            auto pMAC_SupRes = pParam.MAC_SupRes;
            auto ppMAC_SupRes = ppParam.MAC_SupRes;
            auto MAC_Pivot_Trend = cParam.MAC_Pivot_Trend;

            auto lowestLow = cParam.lowestLow == 0 ? cLow : cParam.lowestLow;
            auto plowestLow = pParam.lowestLow;

            auto HighestHigh = cParam.HighestHigh == 0 ? cHigh : cParam.HighestHigh;
            auto pHighestHigh = pParam.HighestHigh;

            auto ATL = cParam.ATL == 0 ? cLow : cParam.ATL;
            auto pATL = pParam.ATL;
            auto ATH = cParam.ATH == 0 ? cHigh : cParam.ATH;
            auto pATH = pParam.ATH;

            
            lowestLow = cLow < lowestLow ? cLow : lowestLow;
            HighestHigh = cHigh > HighestHigh ? cHigh : HighestHigh;

            ATH = cHigh > ATH ? cHigh : ATH;
            ATL = cLow < ATL ? cLow : ATL;

            if (MAC_Pivot_Trend == 1 && ATH > pATH && MAC > MAC_SupRes && SEMC > MAC)
            {
                MAC_SupRes = (std::isnan(MAC)?0.:MAC);
                lowestLow = cLow;
            }
            else if (MAC_Pivot_Trend == -1 && ATL < pATL && MAC < MAC_SupRes && SEMC < MAC)
            {
                MAC_SupRes = (std::isnan(MAC)?0.:MAC);
                HighestHigh = cHigh;
            }
            if (MAC_Pivot_Trend == 1 && MAC < MAC_SupRes && SEMC < MAC && pMAC < pMAC_SupRes && ppMAC < ppMAC_SupRes && cLow < plowestLow && cClose < MAC && pClose < pMAC )
            {
                if (SEMC > MAC)
                {
                    MAC_Pivot_Trend = -1;
                    ATH = cHigh;
                    ATL = cLow;
                    MAC_SupRes = HighestHigh;
                    HighestHigh = cHigh;
                    lowestLow = cLow;
                }
                else if (SEMC <= MAC)
                {
                    MAC_Pivot_Trend = -1;
                    ATH = cHigh;
                    ATL = cLow;
                    MAC_SupRes = (std::isnan(MAC)?0.:MAC);
                    HighestHigh = cHigh;
                    lowestLow = cLow;
                }
            }
            if (MAC_Pivot_Trend == -1 && MAC > MAC_SupRes && SEMC > MAC && pMAC > pMAC_SupRes && ppMAC > ppMAC_SupRes && cHigh > pHighestHigh && cClose > MAC && pClose > pMAC )
            {
                if (SEMC < MAC)
                {
                    MAC_Pivot_Trend = 1;
                    ATH = cHigh;
                    ATL = cLow;
                    MAC_SupRes = lowestLow;
                    HighestHigh = cHigh;
                    lowestLow = cLow;
                }
                else if (SEMC >= MAC)
                {
                    MAC_Pivot_Trend = 1;
                    ATH = cHigh;
                    ATL = cLow;
                    MAC_SupRes = (std::isnan(MAC)?0.:MAC);
                    HighestHigh = cHigh;
                    lowestLow = cLow;
                }
            }
            cParam.MAC = (std::isnan(MAC)?0.:MAC);
            cParam.MAC_Pivot_Trend = MAC_Pivot_Trend;
            cParam.MAC_SupRes = MAC_SupRes;
            cParam.ATH = ATH;
            cParam.ATL = ATL;
            cParam.lowestLow = lowestLow;
            cParam.HighestHigh = HighestHigh;

        }
void publish(){
            

            out(0,cParam.SEMMA_Cross);
            out(1,cParam.SEMMA_Confirm_L);
            out(2,cParam.SEMMA_Support);
            out(3,cParam.SEMMA_Resistance);
            out(4,cParam.SEMUB_Support);
            out(5,cParam.MAC_Pivot_Trend);
            out(6,cParam.MAC_SupRes);
            out(7,cParam.ATH);
            out(8,cParam.ATL);
            out(9,cParam.lowestLow);
            out(10,cParam.HighestHigh);
        }
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){
            
            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;


            auto SEMC = c.read(input[0],NAN);
            auto MAC = c.read(input[1],NAN);
            auto UBC = c.read(input[2],NAN);
            auto LBC = c.read(input[3],NAN);
            auto CUBLBDir2 = c.read(input[4],0);

            if (std::isnan(SEMC) || std::isnan(MAC)) return;

            support(c,p,pp,bars);

            auto SEMMA_Cross = cParam.SEMMA_Cross;
            auto SEMMA_Confirm_L = cParam.SEMMA_Confirm_L;
            auto SEMMA_Support = cParam.SEMMA_Support;
            auto SEMMA_Resistance = cParam.SEMMA_Resistance;
            auto SEMUB_Support = cParam.SEMUB_Support;



            

            
            
            
            
            
            if (SEMMA_Cross != 0 && SEMC > UBC)
            {
                SEMMA_Cross = 0;
            }

            
            if (SEMMA_Cross != -1 && SEMC < MAC && cClose < SEMC)
            {
                SEMMA_Cross = -1;
            }
            if (SEMMA_Cross == -1 && SEMC > MAC && cClose > SEMC)
            {
                SEMMA_Cross = 1;
            }

            

            if (SEMMA_Confirm_L == 0.1 && SEMC < MAC)
            {
                SEMMA_Confirm_L = 0;
            }
            if (SEMMA_Confirm_L == 1 && cHigh < SEMC && SEMC > MAC)
            {
                SEMMA_Confirm_L = 0.1;
            }

            
            if (SEMMA_Confirm_L == 0 && SEMC > MAC && cClose > SEMC)
            {
                SEMMA_Confirm_L = 1;
            }

            

            if (SEMMA_Support != 0 && SEMC < MAC && cClose < SEMC)
            {
                SEMMA_Support = 0;
            }

            
            if (SEMMA_Support == 0 && SEMC > MAC && cClose > SEMC)
            {
                SEMMA_Support = 0.1;
            }
            if (SEMMA_Support == 0.1 && SEMC > UBC && cClose > SEMC)
            {
                SEMMA_Support = 1;
            }
            if (SEMMA_Support == 1 && cHigh < SEMC)
            {
                SEMMA_Support = -1;
            }

            

            if (SEMMA_Resistance != 0 && SEMC > MAC)
            {
                SEMMA_Resistance = 0;
            }

            
            if (SEMMA_Resistance == 0 && SEMC < MAC && cClose < SEMC)
            {
                SEMMA_Resistance = -0.1;
            }
            if (SEMMA_Resistance == -0.1 && SEMC < LBC && cClose < SEMC)
            {
                SEMMA_Resistance = -1;
            }
            if (SEMMA_Resistance == -1 && cLow > SEMC)
            {
                SEMMA_Resistance = 1;
            }

            

            

            if (SEMUB_Support != 0 && CUBLBDir2 == 1)
            {
                SEMUB_Support = 0;
            }

            
            if (SEMUB_Support == 0 && CUBLBDir2 == -1  && cClose > SEMC)
            {
                SEMUB_Support = 1;
            }
            if (SEMUB_Support == 1 && cHigh < SEMC)
            {
                SEMUB_Support = -1;
            }

            

            cParam.SEMMA_Cross = SEMMA_Cross;
            cParam.SEMMA_Confirm_L = SEMMA_Confirm_L;
            cParam.SEMMA_Support = SEMMA_Support;
            cParam.SEMMA_Resistance = SEMMA_Resistance;
            cParam.SEMUB_Support = SEMUB_Support;

            publish();
        }
};
struct StudyMajorTrends final : Node {
    using Node::Node;
    struct State {
        double MajorTrend=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=1) return;

            
            

            
            
            
            
            
            

            

            auto MAC = c.read(input[0],NAN);
            auto MAC89 = c.read(input[1],NAN);
            auto MAC55 = c.read(input[2],NAN);
            auto MAC34 = c.read(input[3],NAN);
            auto cClose = c.close;


            cParam.MajorTrend = cParam.MajorTrend == 0 ? MAC > MAC89 && MAC > MAC55 && MAC > MAC34 && MAC34 > MAC55 && MAC55 > MAC89 && cClose > MAC ? 1 : -1 : cParam.MajorTrend;

            
            if (cParam.MajorTrend == -1 && MAC > MAC89 && MAC > MAC55 && MAC > MAC34 && MAC34 > MAC55 && MAC55 > MAC89 && cClose > MAC)
            {
                cParam.MajorTrend = 1;
            }
            else if (cParam.MajorTrend == 1 && MAC < MAC89 && MAC < MAC55 && MAC < MAC34 && MAC34 < MAC55 && MAC55 < MAC89 && cClose < MAC)
            {
                cParam.MajorTrend = -1;
            }

            

            
            out(0,cParam.MajorTrend);
        }
};
struct StudyFlag final : Node {
    using Node::Node;
    struct State {
        double Flag_Trend_Upper=0;
        double Flag_Trend_Lower=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){
            

            
            
            

            
            

            
            auto cHigh = c.high;
            auto cLow = c.low;

            auto MAA = c.read(input[0],0.0);
            auto MAZ = c.read(input[1],0.0);
            auto Upper = c.read(input[2],0);
            auto Lower = c.read(input[3],0);


            cParam.Flag_Trend_Lower = cParam.Flag_Trend_Lower == 0 ? MAA > MAZ ? 1 : -1 : cParam.Flag_Trend_Lower;
            cParam.Flag_Trend_Upper = cParam.Flag_Trend_Upper == 0 ? Upper > MAZ ? 1 : -1 : cParam.Flag_Trend_Upper;

            

            if (cParam.Flag_Trend_Lower == -1 && MAA > MAZ && MAA > Upper && cLow > MAA )
            {
                cParam.Flag_Trend_Lower = 1;
            }
            if (cParam.Flag_Trend_Lower == 1 && MAA < MAZ && MAA < Lower && cHigh < MAA )
            {
                cParam.Flag_Trend_Lower = -1;
            }

            

            if (cParam.Flag_Trend_Upper == -1 && MAA > MAZ && Lower > MAZ && cLow > MAA)
            {
                cParam.Flag_Trend_Upper = 1;
            }
            if (cParam.Flag_Trend_Upper == 1 && MAA < MAZ && Upper < MAZ && cHigh < MAA)
            {
                cParam.Flag_Trend_Upper = -1;
            }

            out(0,cParam.Flag_Trend_Upper);
            out(1,cParam.Flag_Trend_Lower);
        }
};
struct StudyLineTrendEx final : Node {
    using Node::Node;
    struct State {
        double MAT=0;
        double MAT_H=0.0;
        double MAT_L=0.0;
        double SEMT=0;
        double SEMT_H=0.0;
        double SEMT_L=0.0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;

            auto MAT = cParam.MAT;
            auto MAT_H = cParam.MAT_H;
            auto MAT_L = cParam.MAT_L;
            auto SEMT = cParam.SEMT;
            auto SEMT_H = cParam.SEMT_H;
            auto SEMT_L = cParam.SEMT_L;

            auto pMAT = pParam.MAT;
            auto pMAT_H = pParam.MAT_H;
            auto pMAT_L = pParam.MAT_L;
            auto ppMAT_H = ppParam.MAT_H;
            auto ppMAT_L = ppParam.MAT_L;
            auto pSEMT = pParam.SEMT;
            auto pSEMT_H = pParam.SEMT_H;
            auto pSEMT_L = pParam.SEMT_L;

            auto SEMC = c.read(input[0],0.0);
            auto pSEMC = p.read(input[0],SEMC);
            auto MAC = c.read(input[1],0.0);
            auto pMAC = p.read(input[1],MAC);
            auto UBC = c.read(input[2],0.0);
            auto LBC = c.read(input[3],0.0);
            auto UB2C = c.read(input[4],0.0);
            auto LB2C = c.read(input[5],0.0);

            if (SEMC == 0 || MAC == 0)
            {
                
                return;
            }

            MAT_H = MAT_H == 0 ? cHigh : MAT_H;
            MAT_L = MAT_L == 0 ? cLow : MAT_L;
            MAT = MAT == 0 ? cClose > MAC ? 1 : -1 : MAT;
            SEMT_H = SEMT_H == 0 ? cHigh : SEMT_H;
            SEMT_L = SEMT_L == 0 ? cLow : SEMT_L;
            SEMT = SEMT == 0 ? cClose > SEMC ? 1 : -1 : SEMT;

            
            if (MAT == 1)
            {
                MAT_H = cHigh > pMAT_H ? cHigh : MAT_H;
                MAT_L = cLow < pMAT_L && cLow < SEMC ? cLow : pMAT_L;
                if ((MAT_H > pMAT_H) || (cClose > SEMC && pMAT_L < MAC))
                {
                    MAT_L = cLow;
                }
            }
            else if (MAT == -1)
            {
                MAT_L = cLow < pMAT_L ? cLow : pMAT_L;
                MAT_H = cHigh > pMAT_H && cHigh > SEMC ? cHigh : pMAT_H;
                if ((MAT_L < pMAT_L) || (cClose < SEMC && pMAT_H > MAC))
                {
                    MAT_H = cHigh;
                }
            }
            if (MAT == 1 && pClose < pMAC && pClose < ppMAT_L && cLow < pLow)
            {
                MAT = -1;
            }
            else if (MAT == -1 && pClose > pMAC && pClose > ppMAT_H && cHigh > pHigh)
            {
                MAT = 1;
            }

            if (MAT != pMAT)  
            {
                MAT_H = cHigh;
                MAT_L = cLow;
            }


            

            

            if (SEMT == 1)
            {
                SEMT_H = cHigh > pSEMT_H ? cHigh : SEMT_H;
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                if (SEMT_H > pSEMT_H)
                {
                    SEMT_L = cLow;
                }
            }
            else if (SEMT == -1)
            {
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                SEMT_H = cHigh > pSEMT_H ? cHigh : pSEMT_H;
                if (SEMT_L < pSEMT_L)
                {
                    SEMT_H = cHigh;
                }
            }

            
            
            
            
            
            
            
            

            if (SEMT == 1 && pClose < pSEMC && cLow < pSEMT_L && cLow < pLow)
            {
                SEMT = -1;
            }
            else if (SEMT == -1 && pClose > pSEMC && cHigh > pSEMT_H && cHigh > pHigh)
            {
                SEMT = 1;
            }

            if (SEMT != pSEMT)  
            {
                SEMT_H = cHigh;
                SEMT_L = cLow;
            }

            cParam.MAT = MAT;
            cParam.MAT_H = MAT_H;
            cParam.MAT_L = MAT_L;
            cParam.SEMT = SEMT;
            cParam.SEMT_H = SEMT_H;
            cParam.SEMT_L = SEMT_L;

           out(0,MAT);
           out(1,MAT_H);
           out(2,MAT_L);
           out(3,SEMT);
           out(4,SEMT_H);
           out(5,SEMT_L);
        }
};
struct StudyTrend2SEM final : Node {
    using Node::Node;
    struct State {
        double MAT=0;
        double MAT_H=0.0;
        double MAT_L=0.0;
        double SEMT=0;
        double SEMT_H=0.0;
        double SEMT_L=0.0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;

            auto MAT = cParam.MAT;
            auto MAT_H = cParam.MAT_H;
            auto MAT_L = cParam.MAT_L;
            auto SEMT = cParam.SEMT;
            auto SEMT_H = cParam.SEMT_H;
            auto SEMT_L = cParam.SEMT_L;

            auto pMAT = pParam.MAT;
            auto pMAT_H = pParam.MAT_H;
            auto pMAT_L = pParam.MAT_L;
            auto ppMAT_H = ppParam.MAT_H;
            auto ppMAT_L = ppParam.MAT_L;
            auto pSEMT = pParam.SEMT;
            auto pSEMT_H = pParam.SEMT_H;
            auto pSEMT_L = pParam.SEMT_L;

            auto SEMC = c.read(input[0],0.0);
            auto pSEMC = p.read(input[0],SEMC);
            auto MAC = c.read(input[1],0.0);
            auto pMAC = p.read(input[1],MAC);

            auto MAC_SupRes = c.read(input[2],0);
            auto MAC_Pivot_Trend = c.read(input[3],0);

            auto SEMZ = c.read(input[4],0.0);
            auto pSEMZ = p.read(input[4],SEMZ);
            auto MAZ = c.read(input[5],0.0);
            auto pMAZ = p.read(input[5],MAZ);

            MAT_H = MAT_H == 0 ? cHigh : MAT_H;
            MAT_L = MAT_L == 0 ? cLow : MAT_L;
            MAT = MAT == 0 ? cClose > MAC ? 1 : -1 : MAT;
            SEMT_H = SEMT_H == 0 ? cHigh : SEMT_H;
            SEMT_L = SEMT_L == 0 ? cLow : SEMT_L;
            SEMT = SEMT == 0 ? cClose > SEMC ? 1 : -1 : SEMT;

            

            if (MAT == 1)
            {
                MAT_H = cHigh > pMAT_H ? cHigh : MAT_H;
                MAT_L = cLow < pMAT_L ? cLow : pMAT_L;
                if ((MAT_H > pMAT_H))
                {
                    MAT_L = cLow;
                }
            }
            else if (MAT == -1)
            {
                MAT_L = cLow < pMAT_L ? cLow : pMAT_L;
                MAT_H = cHigh > pMAT_H ? cHigh : pMAT_H;
                if ((MAT_L < pMAT_L))
                {
                    MAT_H = cHigh;
                }
            }
            if (MAT == 1 && MAC < MAZ && cClose < MAC && cLow < pMAT_L)
            {
                MAT = -1;
            }
            else if (MAT == -1 && MAC > MAZ && cClose > MAC && cHigh > pMAT_H)
            {
                MAT = 1;
            }

            if (MAT != pMAT)  
            {
                MAT_H = cHigh;
                MAT_L = cLow;
            }


            

            

            if (SEMT == 1)
            {
                SEMT_H = cHigh > pSEMT_H ? cHigh : SEMT_H;
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                if (SEMT_H > pSEMT_H)
                {
                    SEMT_L = cLow;
                }
                if (SEMC > SEMZ && pSEMC < pSEMZ)
                {
                    SEMT_L = cLow;
                }
            }
            else if (SEMT == -1)
            {
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                SEMT_H = cHigh > pSEMT_H ? cHigh : pSEMT_H;
                if (SEMT_L < pSEMT_L)
                {
                    SEMT_H = cHigh;
                }
                if (SEMC < SEMZ && pSEMC > pSEMZ)
                {
                    SEMT_H = cHigh;
                }
            }
            if (SEMT == 1 && SEMC < SEMZ && cClose < SEMC && cLow < pSEMT_L)
            {
                SEMT = -1;
            }
            else if (SEMT == -1 && SEMC > SEMZ && cClose > SEMC && cHigh > pSEMT_H)
            {
                SEMT = 1;
            }

            if (SEMT != pSEMT)  
            {
                SEMT_H = cHigh;
                SEMT_L = cLow;
            }

            cParam.MAT = MAT;
            cParam.MAT_H = MAT_H;
            cParam.MAT_L = MAT_L;
            cParam.SEMT = SEMT;
            cParam.SEMT_H = SEMT_H;
            cParam.SEMT_L = SEMT_L;

           out(0,MAT);
           out(1,SEMT);
        }
};
struct StudyTrend3SEM final : Node {
    using Node::Node;
    struct State {
        double MAT=0;
        double MAT_L_Cont_UB2=0.0;
        double MAT_S_Cont_LB2=0.0;
        double SEMT=0;
        double SEMT_H=0.0;
        double SEMT_L=0.0;
        double S_Cont_LB1=0;
        double S_Cont_LB2=0;
        double S_Cont_MAC=0;
        double S_Cont_SEM=0;
        double SEMTLong=0;
        double L_Cont_UB1=0;
        double L_Cont_UB2=0;
        double L_Cont_MAC=0;
        double L_Cont_SEM=0;
        double LB2TLong=0;
        double LLB2_Cont_UB1=0;
        double LLB2_Cont_UB2=0;
        double LLB2_Cont_MAC=0;
        double LLB2_Cont_SEM=0;
        double MAS_LB2C_TLong=0;
        double MAS_LB2C_Cont_MAC=0;
        double MAS_LB2C_Cont_SEM=0;
        double MAS_LB2C_Cont_LB1=0;
        double MAS_LB1C_TLong=0;
        double MAS_LB1C_Cont_MAC=0;
        double Conf_MAs=0;
        double Conf_SEMs=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;

            auto MAT = cParam.MAT;
            auto pMAT = pParam.MAT;
            auto MAT_L_Cont_UB2 = cParam.MAT_L_Cont_UB2;
            auto MAT_S_Cont_LB2 = cParam.MAT_S_Cont_LB2;
            auto SEMT = cParam.SEMT;
            auto SEMT_H = cParam.SEMT_H;
            auto SEMT_L = cParam.SEMT_L;
            auto S_Cont_LB1 = cParam.S_Cont_LB1;
            auto S_Cont_LB2 = cParam.S_Cont_LB2;
            auto S_Cont_MAC = cParam.S_Cont_MAC;
            auto S_Cont_SEM = cParam.S_Cont_SEM;
            auto pS_Cont_SEM = pParam.S_Cont_SEM;
            auto SEMTLong = cParam.SEMTLong;
            auto pSEMTLong = pParam.SEMTLong;
            auto L_Cont_UB1 = cParam.L_Cont_UB1;
            auto pL_Cont_UB1 = pParam.L_Cont_UB1;
            auto L_Cont_UB2 = cParam.L_Cont_UB2;
            auto pL_Cont_UB2 = pParam.L_Cont_UB2;
            auto L_Cont_MAC = cParam.L_Cont_MAC;
            auto pL_Cont_MAC = pParam.L_Cont_MAC;
            auto L_Cont_SEM = cParam.L_Cont_SEM;
            auto pL_Cont_SEM = pParam.L_Cont_SEM;


            auto pSEMT = pParam.SEMT;
            auto pSEMT_H = pParam.SEMT_H;
            auto pSEMT_L = pParam.SEMT_L;

            auto SEMC = c.read(input[0],0.0);
            auto pSEMC = p.read(input[0],SEMC);
            auto MAC = c.read(input[1],0.0);
            
            auto UBLB1_Dir = c.read(input[2],0);
            auto LBC = c.read(input[3],0.0);
            auto LB2C = c.read(input[4],0.0);
            auto UBC = c.read(input[5],0.0);
            auto UB2C = c.read(input[6],0.0);
            auto UB2Z = c.read(input[7],0.0);
            auto LB2Z = c.read(input[8],0.0);
            auto SEMTC = c.read(input[9],0);
            SEMTLong = SEMTLong == 0 ? cClose > SEMC ? 1 : -1 : SEMTLong;

            
            

            auto SEMZ = c.read(input[10],0.0);
            auto pSEMZ = p.read(input[10],SEMZ);
            auto MAZ = c.read(input[11],0.0);
            auto pMAZ = p.read(input[11],MAZ);
            auto SEMTZ = c.read(input[12],0);
            auto UBLB2_DirZ = c.read(input[13],0);
            auto LB1Z = c.read(input[14],0.0);


            auto LB2TLong = cParam.LB2TLong;
            auto pLB2TLong = pParam.LB2TLong;
            auto LLB2_Cont_UB1 = cParam.LLB2_Cont_UB1;
            auto pLLB2_Cont_UB1 = pParam.LLB2_Cont_UB1;
            auto LLB2_Cont_UB2 = cParam.LLB2_Cont_UB2;
            auto pLLB2_Cont_UB2 = pParam.LLB2_Cont_UB2;
            auto LLB2_Cont_MAC = cParam.LLB2_Cont_MAC;
            auto pLLB2_Cont_MAC = pParam.LLB2_Cont_MAC;
            auto LLB2_Cont_SEM = cParam.LLB2_Cont_SEM;
            auto pLLB2_Cont_SEM = pParam.LLB2_Cont_SEM;

            auto MAS_LB2C_TLong = cParam.MAS_LB2C_TLong;
            auto pMAS_LB2C_TLong = pParam.MAS_LB2C_TLong;
            auto MAS_LB2C_Cont_MAC = cParam.MAS_LB2C_Cont_MAC;
            auto pMAS_LB2C_Cont_MAC = pParam.MAS_LB2C_Cont_MAC;
            auto MAS_LB2C_Cont_SEM = cParam.MAS_LB2C_Cont_SEM;
            auto pMAS_LB2C_Cont_SEM = pParam.MAS_LB2C_Cont_SEM;
            auto MAS_LB2C_Cont_LB1 = cParam.MAS_LB2C_Cont_LB1;
            auto pMAS_LB2C_Cont_LB1 = pParam.MAS_LB2C_Cont_LB1;

            auto MAS_LB1C_TLong = cParam.MAS_LB1C_TLong;
            auto pMAS_LB1C_TLong = pParam.MAS_LB1C_TLong;
            auto MAS_LB1C_Cont_MAC = cParam.MAS_LB1C_Cont_MAC;
            auto pMAS_LB1C_Cont_MAC = pParam.MAS_LB1C_Cont_MAC;

            auto Conf_MAs = cParam.Conf_MAs;
            auto pConf_MAs = pParam.Conf_MAs;
            auto Conf_SEMs = cParam.Conf_SEMs;
            auto pConf_SEMs = pParam.Conf_SEMs;

            MAT = MAT == 0 ? cClose > MAC ? 1 : -1 : MAT;
            SEMT_H = SEMT_H == 0 ? cHigh : SEMT_H;
            SEMT_L = SEMT_L == 0 ? cLow : SEMT_L;
            SEMT = SEMT == 0 ? cClose > SEMC ? 1 : -1 : SEMT;

            LB2TLong = LB2TLong == 0 ? SEMC > LB2Z ? 1 : -1 : LB2TLong;
            MAS_LB2C_TLong = MAS_LB2C_TLong == 0 ? MAC > LB2Z ? 1 : -1 : MAS_LB2C_TLong;
            MAS_LB1C_TLong = MAS_LB1C_TLong == 0 ? MAC > LB1Z ? 1 : -1 : MAS_LB1C_TLong;

            Conf_MAs = Conf_MAs == 0 ? MAC > MAZ ? 1 : -1 : Conf_MAs;
            Conf_SEMs = Conf_SEMs == 0 ? SEMC > SEMZ ? 1 : -1 : Conf_SEMs;

            

            if (MAT == 1 && MAC < MAZ && cClose < MAC)
            {
                MAT = -1;
            }
            else if (MAT == -1 && MAC > MAZ && cClose > MAC)
            {
                MAT = 1;
            }


            if (MAT_L_Cont_UB2 == 0 && MAT == 1 && pMAT == -1 && UBLB2_DirZ == 1)
            {
                MAT_L_Cont_UB2 = 1;
            }
            if (MAT_L_Cont_UB2 != 0 && cHigh >= UB2Z)
            {
                MAT_L_Cont_UB2 = 0;
            }


            

            if (SEMT == 1)
            {
                SEMT_H = cHigh > pSEMT_H ? cHigh : SEMT_H;
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                if (SEMT_H > pSEMT_H)
                {
                    SEMT_L = cLow;
                }
                if (SEMC > SEMZ && pSEMC < pSEMZ)
                {
                    SEMT_L = cLow;
                }
            }
            else if (SEMT == -1)
            {
                SEMT_L = cLow < pSEMT_L ? cLow : pSEMT_L;
                SEMT_H = cHigh > pSEMT_H ? cHigh : pSEMT_H;
                if (SEMT_L < pSEMT_L)
                {
                    SEMT_H = cHigh;
                }
                if (SEMC < SEMZ && pSEMC > pSEMZ)
                {
                    SEMT_H = cHigh;
                }
            }
            if (SEMT == 1 && SEMC < SEMZ && cHigh < SEMC)
            {
                SEMT = -1;
            }
            else if (SEMT == -1 && SEMC > SEMZ && cLow > SEMC && cHigh > pSEMT_H)
            {
                SEMT = 1;
            }

            
            
            
            
            

            

            if (S_Cont_LB1 == 0 && SEMT == -1 && pSEMT == 1 && UBLB1_Dir == -1)
            {
                S_Cont_LB1 = -0.9;
            }
            if (S_Cont_LB1 == -0.9 && UBLB1_Dir == -1 && SEMTZ == -1)
            {
                S_Cont_LB1 = -1;
            }
            if (S_Cont_LB1 != 0 && cLow <= LBC)
            {
                S_Cont_LB1 = 0;
            }
            if (S_Cont_LB2 == 0 && SEMT == -1 && pSEMT == 1 && UBLB1_Dir == -1)
            {
                S_Cont_LB2 = -0.9;
            }
            if (S_Cont_LB2 == -0.9 && UBLB1_Dir == -1 && SEMTZ == -1)
            {
                S_Cont_LB2 = -1;
            }
            if (S_Cont_LB2 != 0 && cLow <= LB2C)
            {
                S_Cont_LB2 = 0;
            }

            if (S_Cont_MAC == 0 && SEMT == -1 && pSEMT == 1 && UBLB1_Dir == -1)
            {
                S_Cont_MAC = -1;
            }
            if (S_Cont_MAC == -1 && cLow <= MAC)
            {
                S_Cont_MAC = 0;
            }

            if (S_Cont_SEM == 0 && SEMT == -1 && pSEMT == 1 && UBLB1_Dir == -1)
            {
                S_Cont_SEM = -1;
            }
            if (S_Cont_SEM == -1 && SEMC <= MAC)
            {
                S_Cont_SEM = 0;
            }

            
            if (SEMTLong == 1 && SEMC < SEMZ && cHigh < SEMC)
            {
                SEMTLong = -1;
            }
            else if (SEMTLong == -1 && SEMC > SEMZ && cLow > SEMC)
            {
                SEMTLong = 1;
            }


            if (L_Cont_SEM == 0 && SEMTLong == 1 && pSEMTLong == -1)
            {
                L_Cont_SEM = 1;
            }
            if (L_Cont_SEM == 1 && SEMC >= MAC)
            {
                L_Cont_SEM = 0;
            }

            if (L_Cont_UB1 == 0 && SEMTLong == 1 && pSEMTLong == -1 && UBLB1_Dir == 1)
            {
                L_Cont_UB1 = 1;
            }
            
            
            
            
            if (L_Cont_UB1 != 0 && cHigh >= UBC)
            {
                L_Cont_UB1 = 0;
            }

            if (L_Cont_UB2 == 0 && SEMTLong == 1 && pSEMTLong == -1 && UBLB1_Dir == 1)
            {
                L_Cont_UB2 = 1;
            }
            
            
            
            
            if (L_Cont_UB2 != 0 && cHigh >= UB2C)
            {
                L_Cont_UB2 = 0;
            }

            if (L_Cont_MAC == 0 && SEMTLong == 1 && pSEMTLong == -1 && UBLB1_Dir == 1)
            {
                L_Cont_MAC = 1;
            }
            
            
            
            
            if (L_Cont_MAC != 0 && cHigh >= MAC)
            {
                L_Cont_MAC = 0;
            }

            
            if (LB2TLong == 1 && SEMC < LB2Z && cClose < SEMC)
            {
                LB2TLong = -1;
            }
            else if (LB2TLong == -1 && SEMC > LB2Z && cLow > SEMC)
            {
                LB2TLong = 1;
            }


            if (LLB2_Cont_SEM == 0 && LB2TLong == 1 && pLB2TLong == -1)
            {
                LLB2_Cont_SEM = 1;
            }
            if (LLB2_Cont_SEM == 1 && SEMC >= MAC)
            {
                LLB2_Cont_SEM = 0;
            }
            if (LLB2_Cont_UB1 == 0 && LB2TLong == 1 && pLB2TLong == -1 && UBLB1_Dir == 1)
            {
                LLB2_Cont_UB1 = 1;
            }
            if (LLB2_Cont_UB1 != 0 && cHigh >= UBC)
            {
                LLB2_Cont_UB1 = 0;
            }

            if (LLB2_Cont_UB2 == 0 && LB2TLong == 1 && pLB2TLong == -1 && UBLB1_Dir == 1)
            {
                LLB2_Cont_UB2 = 1;
            }
            if (LLB2_Cont_UB2 != 0 && cHigh >= UB2C)
            {
                LLB2_Cont_UB2 = 0;
            }

            if (LLB2_Cont_MAC == 0 && LB2TLong == 1 && pLB2TLong == -1 && UBLB1_Dir == 1)
            {
                LLB2_Cont_MAC = 1;
            }
            if (LLB2_Cont_MAC != 0 && cHigh >= MAC)
            {
                LLB2_Cont_MAC = 0;
            }

            
            if (MAS_LB2C_TLong == 1 && MAC < LB2Z && cClose < MAC)
            {
                MAS_LB2C_TLong = -1;
            }
            else if (MAS_LB2C_TLong == -1 && MAC > LB2Z && cLow > MAC)
            {
                MAS_LB2C_TLong = 1;
            }


            if (MAS_LB2C_Cont_SEM == 0 && MAS_LB2C_TLong == 1 && pMAS_LB2C_TLong == -1)
            {
                MAS_LB2C_Cont_SEM = 1;
            }
            if (MAS_LB2C_Cont_SEM == 1 && cHigh >= SEMZ)
            {
                MAS_LB2C_Cont_SEM = 0;
            }
            if (MAS_LB2C_Cont_MAC == 0 && MAS_LB2C_TLong == 1 && pMAS_LB2C_TLong == -1)
            {
                MAS_LB2C_Cont_MAC = 1;
            }
            if (MAS_LB2C_Cont_MAC != 0 && cHigh >= MAZ)
            {
                MAS_LB2C_Cont_MAC = 0;
            }
            if (MAS_LB2C_Cont_LB1 == 0 && MAS_LB2C_TLong == 1 && pMAS_LB2C_TLong == -1)
            {
                MAS_LB2C_Cont_LB1 = 1;
            }
            if (MAS_LB2C_Cont_LB1 != 0 && cHigh >= LB1Z)
            {
                MAS_LB2C_Cont_LB1 = 0;
            }

            
            if (MAS_LB1C_TLong == 1 && MAC < LB1Z && cClose < MAC)
            {
                MAS_LB1C_TLong = -1;
            }
            else if (MAS_LB1C_TLong == -1 && MAC > LB1Z && cLow > MAC)
            {
                MAS_LB1C_TLong = 1;
            }

            if (MAS_LB1C_Cont_MAC == 0 && MAS_LB1C_TLong == 1 && pMAS_LB1C_TLong == -1)
            {
                MAS_LB1C_Cont_MAC = 1;
            }
            if (MAS_LB1C_Cont_MAC != 0 && cHigh >= MAZ)
            {
                MAS_LB1C_Cont_MAC = 0;
            }

            
            if (Conf_MAs == 1 && MAC < MAZ && cHigh < MAC)
            {
                Conf_MAs = -1;
            }
            else if (Conf_MAs == -1 && MAC > MAZ && cLow > MAC)
            {
                Conf_MAs = 1;
            }

            
            if (Conf_SEMs == 1 && SEMC < SEMZ && cHigh < SEMC)
            {
                Conf_SEMs = -1;
            }
            else if (Conf_SEMs == -1 && SEMC > SEMZ && cLow > SEMC)
            {
                Conf_SEMs = 1;
            }


            cParam.MAT = MAT;
            cParam.MAT_L_Cont_UB2 = MAT_L_Cont_UB2;
            cParam.MAT_S_Cont_LB2 = MAT_S_Cont_LB2;
            cParam.SEMT = SEMT;
            cParam.SEMT_H = SEMT_H;
            cParam.SEMT_L = SEMT_L;
            cParam.S_Cont_LB1 = S_Cont_LB1;
            cParam.S_Cont_LB2 = S_Cont_LB2;
            cParam.S_Cont_MAC = S_Cont_MAC;
            cParam.S_Cont_SEM = S_Cont_SEM;
            cParam.SEMTLong = SEMTLong;
            cParam.L_Cont_UB1 = L_Cont_UB1;
            cParam.L_Cont_UB2 = L_Cont_UB2;
            cParam.L_Cont_MAC = L_Cont_MAC;
            cParam.L_Cont_SEM = L_Cont_SEM;
            cParam.LB2TLong = LB2TLong;
            cParam.LLB2_Cont_UB1 = LLB2_Cont_UB1;
            cParam.LLB2_Cont_UB2 = LLB2_Cont_UB2;
            cParam.LLB2_Cont_MAC = LLB2_Cont_MAC;
            cParam.LLB2_Cont_SEM = LLB2_Cont_SEM;
            cParam.MAS_LB2C_TLong = MAS_LB2C_TLong;
            cParam.MAS_LB2C_Cont_MAC = MAS_LB2C_Cont_MAC;
            cParam.MAS_LB2C_Cont_SEM = MAS_LB2C_Cont_SEM;
            cParam.MAS_LB2C_Cont_LB1 = MAS_LB2C_Cont_LB1;
            cParam.MAS_LB1C_TLong = MAS_LB1C_TLong;
            cParam.MAS_LB1C_Cont_MAC = MAS_LB1C_Cont_MAC;
            cParam.Conf_MAs = Conf_MAs;
            cParam.Conf_SEMs = Conf_SEMs;

            
            out(0,MAT);
            out(1,MAT_L_Cont_UB2);
            out(2,MAT_S_Cont_LB2);
            out(3,SEMT);
            out(4,S_Cont_LB1);
            out(5,S_Cont_LB2);
            out(6,S_Cont_MAC);
            out(7,S_Cont_SEM);
            out(8,SEMTLong);
            out(9,L_Cont_UB1);
            out(10,L_Cont_UB2);
            out(11,L_Cont_MAC);
            out(12,L_Cont_SEM);
            out(13,LB2TLong);
            out(14,LLB2_Cont_UB1);
            out(15,LLB2_Cont_UB2);
            out(16,LLB2_Cont_MAC);
            out(17,LLB2_Cont_SEM);
            out(18,MAS_LB2C_TLong);
            out(19,MAS_LB2C_Cont_MAC);
            out(20,MAS_LB2C_Cont_SEM);
            out(21,MAS_LB2C_Cont_LB1);
            out(22,MAS_LB1C_TLong);
            out(23,MAS_LB1C_Cont_MAC);
            out(24,Conf_MAs);
            out(25,Conf_SEMs);

        }
};
struct StudyTrend3MA final : Node {
    using Node::Node;
    struct State {
        double MAT=0;
        double MAT_H=0.0;
        double MAT_L=0.0;
        double L4_L2_cont=0;
        double C_L3_H=0;
        double C_L3_L=0;
        double C_L3_T=0;
        double C_L2_H=0;
        double C_L2_L=0;
        double C_L2_T=0;
        double L2_L1_S_cont_MAC=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;

            auto MAT = cParam.MAT;
            auto MAT_H = cParam.MAT_H;
            auto MAT_L = cParam.MAT_L;
            auto L4_L2_cont = cParam.L4_L2_cont;
            auto C_L3_T = cParam.C_L3_T;
            auto C_L3_H = cParam.C_L3_H;
            auto C_L3_L = cParam.C_L3_L;
            auto C_L2_T = cParam.C_L2_T;
            auto C_L2_H = cParam.C_L2_H;
            auto C_L2_L = cParam.C_L2_L;

            auto pMAT = pParam.MAT;
            auto pMAT_H = pParam.MAT_H;
            auto pMAT_L = pParam.MAT_L;

            auto L2_L1_S_cont_MAC = cParam.L2_L1_S_cont_MAC;
            auto pL2_L1_S_cont_MAC = pParam.L2_L1_S_cont_MAC;

            auto MAC = c.read(input[0],0.0);
            auto MAL4 = c.read(input[1],0.0);
            auto MAL3 = c.read(input[2],0.0);
            auto MAL2 = c.read(input[3],0.0);
            auto MAL1 = c.read(input[4],0.0);
            auto pMAL1 = p.read(input[4],0.0);
            auto pMAL2 = p.read(input[3],0.0);
            auto LB2C = c.read(input[5],0.0);
            auto UBLB1_Dir = c.read(input[6],0);
            auto UBLB2_Dir = c.read(input[7],0);
            auto MAC_SupRes = c.read(input[8],0);
            auto MAC_Pivot_Trend = c.read(input[9],0);

            MAT_H = MAT_H == 0 ? cHigh : MAT_H;
            MAT_L = MAT_L == 0 ? cLow : MAT_L;
            MAT = MAT == 0 ? MAL4 > MAC && cClose > MAL4 ? 1 : -1 : MAT;
            C_L3_T = C_L3_T == 0 ? MAL3 > MAC && cClose > MAL3 ? 1 : -1 : C_L3_T;
            C_L3_H = C_L3_H == 0 ? cHigh : C_L3_H;
            C_L3_L = C_L3_L == 0 ? cLow : C_L3_L;
            C_L2_T = C_L2_T == 0 ? MAL2 > MAC && cClose > MAL2 ? 1 : -1 : C_L2_T;
            C_L2_H = C_L2_H == 0 ? cHigh : C_L2_H;
            C_L2_L = C_L2_L == 0 ? cLow : C_L2_L;

            

            if (MAT == 1)
            {
                MAT_H = cHigh > pMAT_H ? cHigh : MAT_H;
                MAT_L = cLow < pMAT_L ? cLow : pMAT_L;
                if ((MAT_H > pMAT_H))
                {
                    MAT_L = cLow;
                }
            }
            else if (MAT == -1)
            {
                MAT_L = cLow < pMAT_L ? cLow : pMAT_L;
                MAT_H = cHigh > pMAT_H ? cHigh : pMAT_H;
                if ((MAT_L < pMAT_L))
                {
                    MAT_H = cHigh;
                }
            }
            if (MAT == 1 && MAL4 < MAC && MAL3 < MAC && MAL2 < MAC && MAL1 < MAC && cHigh < MAL4 && cHigh < MAL3 && cHigh < MAL2 && cHigh < MAL1 && cLow < pMAT_L)
            {
                MAT = -1;
            }
            else if (MAT == -1 && MAL4 > MAC && MAL3 > MAC && MAL2 > MAC && MAL1 > MAC && cLow > MAL4 && cLow > MAL3 && cLow > MAL2 && cLow > MAL1 && cHigh > pMAT_H)
            {
                MAT = 1;
            }

            if (MAT != pMAT)  
            {
                MAT_H = cHigh;
                MAT_L = cLow;
            }


            
            

            if (C_L3_T == 1)
            {
                C_L3_H = cHigh > pParam.C_L3_H ? cHigh : C_L3_H;
                C_L3_L = cLow < pParam.C_L3_L ? cLow : pParam.C_L3_L;
                if ((C_L3_H > pParam.C_L3_H))
                {
                    C_L3_L = cLow;
                }
            }
            else if (C_L3_T == -1)
            {
                C_L3_L = cLow < pParam.C_L3_L ? cLow : pParam.C_L3_L;
                C_L3_H = cHigh > pParam.C_L3_H ? cHigh : pParam.C_L3_H;
                if ((C_L3_L < pParam.C_L3_L))
                {
                    C_L3_H = cHigh;
                }
            }
            if (C_L3_T == 1 && MAL3 < MAC && cHigh < MAL3 && cLow < pParam.C_L3_L)
            {
                C_L3_T = -1;
            }
            else if (C_L3_T == -1 && MAL3 > MAC && cLow > MAL3 && cHigh > pParam.C_L3_H)
            {
                C_L3_T = 1;
            }

            if (C_L3_T != pParam.C_L3_T)  
            {
                C_L3_H = cHigh;
                C_L3_L = cLow;
            }

            
            

            if (C_L2_T == 1)
            {
                C_L2_H = cHigh > pParam.C_L2_H ? cHigh : C_L2_H;
                C_L2_L = cLow < pParam.C_L2_L ? cLow : pParam.C_L2_L;
                if ((C_L2_H > pParam.C_L2_H))
                {
                    C_L2_L = cLow;
                }
            }
            else if (C_L2_T == -1)
            {
                C_L2_L = cLow < pParam.C_L2_L ? cLow : pParam.C_L2_L;
                C_L2_H = cHigh > pParam.C_L2_H ? cHigh : pParam.C_L2_H;
                if ((C_L2_L < pParam.C_L2_L))
                {
                    C_L2_H = cHigh;
                }
            }
            if (C_L2_T == 1 && MAL2 < MAC && cHigh < MAL2 && cLow < pParam.C_L2_L)
            {
                C_L2_T = -1;
            }
            else if (C_L2_T == -1 && MAL2 > MAC && cLow > MAL2 && cHigh > pParam.C_L2_H)
            {
                C_L2_T = 1;
            }

            if (C_L2_T != pParam.C_L2_T)  
            {
                C_L2_H = cHigh;
                C_L2_L = cLow;
            }


 
            

            if (L4_L2_cont == 0 && MAT == 1 && MAC_Pivot_Trend == 1 && MAC > MAC_SupRes && MAL4 > MAC && MAL3 > MAC && MAL2 > MAC && MAL1 > MAC && cLow > MAL4 && cLow > MAL3 && cLow > MAL2 && cLow > MAL1)
            {
                L4_L2_cont = 0.1;
            }
            if (L4_L2_cont == 0.1 && MAT == 1 && MAL4 < MAL2 && cHigh < MAL4 && UBLB2_Dir == -1)
            {
                L4_L2_cont = -1;
            }
            if (L4_L2_cont == -1 && cLow <= LB2C)
            {
                L4_L2_cont = 0;
            }

            
            if (L2_L1_S_cont_MAC == 0 && pMAL2 > pMAL1 && MAL2 < MAL1)
            {
                L2_L1_S_cont_MAC = -0.1;
            }
            if (L2_L1_S_cont_MAC == -0.1 && MAL2 < MAL1 && cClose < MAL2)
            {
                L2_L1_S_cont_MAC = -1;
            }
            if (L2_L1_S_cont_MAC < 0 && cLow <= MAC)
            {
                L2_L1_S_cont_MAC = 0;
            }


            cParam.MAT = MAT;
            cParam.MAT_H = MAT_H;
            cParam.MAT_L = MAT_L;
            cParam.L4_L2_cont = L4_L2_cont;
            cParam.C_L3_T = C_L3_T;
            cParam.C_L3_H = C_L3_H;
            cParam.C_L3_L = C_L3_L;
            cParam.C_L2_T = C_L2_T;
            cParam.C_L2_H = C_L2_H;
            cParam.C_L2_L = C_L2_L;
            cParam.L2_L1_S_cont_MAC = L2_L1_S_cont_MAC;

           out(0,MAT);
           out(1,L4_L2_cont);
           out(2,C_L3_T);
           out(3,C_L2_T);
           out(4,L2_L1_S_cont_MAC);
        }
};
struct StudyPivot2Cycles final : Node {
    using Node::Node;
    struct State {
        double Pivot_T=0.0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            

            
            
            

            auto MAC_Pivot_Trend = c.read(input[0],0);
            auto pMAC_Pivot_Trend = p.read(input[0],0);
            auto MAC_SupRes = c.read(input[1],0);
            auto pMAC_SupRes = p.read(input[1],0);
            auto MAL_Pivot_Trend = c.read(input[2],0);
            auto pMAL_Pivot_Trend = p.read(input[2],0);
            auto MAL_SupRes = c.read(input[3],0);
            auto pMAL_SupRes = p.read(input[3],0);
    
            
            
            if (cParam.Pivot_T > 0 && MAC_Pivot_Trend == -1)
            {
                cParam.Pivot_T = 0;
            }
            if (cParam.Pivot_T > 0 && MAC_SupRes > pMAC_SupRes)
            {
                cParam.Pivot_T = 0;
            }



            if (cParam.Pivot_T == 0 && MAC_Pivot_Trend == 1 && MAL_Pivot_Trend == -1 && pMAL_Pivot_Trend == 1)
            {
                cParam.Pivot_T = 0.1;
            }
            if (cParam.Pivot_T == 0.1 && MAC_Pivot_Trend == 1 && MAL_Pivot_Trend == 1 && pMAL_Pivot_Trend == -1)
            {
                cParam.Pivot_T = 1;
            }

           out(0,cParam.Pivot_T);
        }
};
struct StudyPivotStatus final : Node {
    using Node::Node;
    struct State {
        double C_Pivot_Status=0;
        double C_Pivot_Status_Cont=0.0;
        double C_Pivot_Status_Long=0;
        double C_Pivot_Status_Odd=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;

            auto C_Pivot_Status = cParam.C_Pivot_Status;
            auto pC_Pivot_Status = pParam.C_Pivot_Status;
            auto C_Pivot_Status_Cont = cParam.C_Pivot_Status_Cont;
            auto pC_Pivot_Status_Cont = pParam.C_Pivot_Status_Cont;
            auto C_Pivot_Status_Long = cParam.C_Pivot_Status_Long;
            auto C_Pivot_Status_Odd = cParam.C_Pivot_Status_Odd;

            auto MAC_Pivot_Trend = c.read(input[0],0);
            auto MAC_SupRes = c.read(input[1],0);
            auto pMAC_SupRes = p.read(input[1],0);
            auto LB1C = c.read(input[2],0);
            auto LB2C = c.read(input[3],0);
            auto UB1C = c.read(input[4],0);
            auto UB2C = c.read(input[5],0);
            auto MAC = c.read(input[6],0);
            auto pMAC = p.read(input[6],0);

            

            if (C_Pivot_Status == 0 && MAC_Pivot_Trend == 1 && LB1C > MAC_SupRes)
            {
                C_Pivot_Status = -1;
            }
            if (C_Pivot_Status == -1 && MAC_Pivot_Trend == 1 && LB2C > MAC_SupRes)
            {
                C_Pivot_Status = -2;
            }
            if (C_Pivot_Status < 0 && MAC_SupRes != pMAC_SupRes)
            {
                C_Pivot_Status = 0;
            }

            

            if (C_Pivot_Status_Cont != 0 && MAC_SupRes != pMAC_SupRes)
            {
                C_Pivot_Status_Cont = 0;
            }
            if (C_Pivot_Status_Cont == 0 && MAC_Pivot_Trend == 1 && pHigh < pMAC && cClose < MAC && cLow < pLow)
            {
                C_Pivot_Status_Cont = -1;
            }
            if (C_Pivot_Status_Cont == -1 && cLow <= MAC_SupRes)
            {
                C_Pivot_Status_Cont = 0.1;
            }


            

            if (C_Pivot_Status_Long == 0 && MAC_Pivot_Trend == -1 && UB1C < MAC_SupRes)
            {
                C_Pivot_Status_Long = 1;
            }
            if (C_Pivot_Status_Long == 1 && MAC_Pivot_Trend == -1 && UB2C < MAC_SupRes)
            {
                C_Pivot_Status_Long = 2;
            }
            if (C_Pivot_Status_Long == 0 && MAC_Pivot_Trend == 1 && UB1C < MAC_SupRes)
            {
                C_Pivot_Status_Long = 3;
            }
            if (C_Pivot_Status_Long == 3 && MAC_Pivot_Trend == 1 && UB2C < MAC_SupRes)
            {
                C_Pivot_Status_Long = 4;
            }
            if (C_Pivot_Status_Long > 0 && MAC_SupRes != pMAC_SupRes)
            {
                C_Pivot_Status_Long = 0;
            }


            

            if (C_Pivot_Status_Odd == 0 && MAC_Pivot_Trend == -1 && LB1C > MAC_SupRes)
            {
                C_Pivot_Status_Odd = 1;
            }
            if (C_Pivot_Status_Odd == 1 && MAC_Pivot_Trend == -1 && LB2C > MAC_SupRes)
            {
                C_Pivot_Status_Odd = 2;
            }
            if (C_Pivot_Status_Odd > 0 && MAC_SupRes != pMAC_SupRes)
            {
                C_Pivot_Status_Odd = 0;
            }
            


            

            cParam.C_Pivot_Status = C_Pivot_Status;
            cParam.C_Pivot_Status_Cont = C_Pivot_Status_Cont;
            cParam.C_Pivot_Status_Long = C_Pivot_Status_Long;
            cParam.C_Pivot_Status_Odd = C_Pivot_Status_Odd;

           out(0,C_Pivot_Status);
           out(1,C_Pivot_Status_Cont);
           out(2,C_Pivot_Status_Long);
           out(3,C_Pivot_Status_Odd);
        }
};
struct StudyCycleTrendEx final : Node {
    using Node::Node;
    struct State {
        double SEM_MA=0.0;
        double SEM_Trend=0.0;
        double SEM_Long_Trend=0;
        double SEM_Short_Trend=0;
        double SEM_MA_ConfBreak=0;
    } cParam,pParam,ppParam;
void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }
void calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){if(bars<=2) return;

            
            
            

            
            
            

            
            
            
            

            auto cClose = c.close;
            auto cHigh = c.high;
            auto cLow = c.low;
            auto pClose = p.close;
            auto pHigh = p.high;
            auto pLow = p.low;

            auto SEM_MA = cParam.SEM_MA;
            auto SEM_Trend = cParam.SEM_Trend;
            auto SEM_Long_Trend = cParam.SEM_Long_Trend;
            auto SEM_Short_Trend = cParam.SEM_Short_Trend;
            auto SEM_MA_ConfBreak = cParam.SEM_MA_ConfBreak;

            auto MAC = c.read(input[0],0.0);
            auto SEMC = c.read(input[1],0.0);
            auto UBC = c.read(input[2],0.0);
            auto LBC = c.read(input[3],0.0);
            auto CUBLBDir2 = c.read(input[4],0);
            auto SEMT = c.read(input[5],0);
            auto pSEMT = p.read(input[5],SEMT);

            

            if (SEM_MA == 0 && SEMC > UBC && CUBLBDir2 == -1 && cLow > SEMC)
            {
                SEM_MA = 1.1;
            }
            if (SEM_MA == 0 && SEMC > UBC && CUBLBDir2 == -1 && cLow > SEMC)
            {
                SEM_MA = 1.1;
            }
            if (SEM_MA == 1.1 && SEMT == -1 && pSEMT == 1)
            {
                SEM_MA = -1;
            }
            else if (SEM_MA == -1 && SEMC < MAC)
            {
                SEM_MA = 0;
            }
            else if (SEM_MA == 0 && SEMC < LBC && CUBLBDir2 == 1 && cHigh < SEMC)
            {
                SEM_MA = -1.1;
            }
            if (SEM_MA == -1.1 && SEMT == 1 && pSEMT == -1)
            {
                SEM_MA = 1;
            }
            else if (SEM_MA == 1 && SEMC > MAC)
            {
                SEM_MA = 0;
            }


            



            if (SEM_Trend != 0.1 && SEMC < MAC && cClose < SEMC)
            {
                SEM_Trend = 0;
            }
            if (SEM_Trend == 0 && cLow > SEMC)
            {
                SEM_Trend = 0.1;
            }
            if (SEM_Trend == 0.1 && SEMC > MAC && cLow > SEMC)
            {
                SEM_Trend = 1;
            }
            if (SEM_Trend == 1 && SEMC > UBC && cLow > SEMC)
            {
                SEM_Trend = 1.1;
            }
            if (SEM_Trend == 1.1 && SEMC > UBC && cHigh < SEMC)
            {
                SEM_Trend = -0.1;
            }



            

            if (SEM_Long_Trend == 1 && cHigh < SEMC && cClose < SEMC)
            {
                SEM_Long_Trend = -1;
            }
            else if (SEM_Long_Trend == -1 && SEMC < MAC) 
            {
                SEM_Long_Trend = 0;
            }
            else if (SEM_Long_Trend == 0 && SEMC > UBC && cClose > SEMC && cClose > UBC) 
            {
                SEM_Long_Trend = 1;
            }


            

            if (SEM_Short_Trend == -1 && cLow > SEMC && cClose > SEMC)
            {
                SEM_Short_Trend = 1;
            }
            else if (SEM_Short_Trend == 1 && SEMC > MAC ) 
            {
                SEM_Short_Trend = 0;
            }
            else if (SEM_Short_Trend == 0 && SEMC < LBC && cClose < SEMC && cClose < LBC) 
            {
                SEM_Short_Trend = -1;
            }

            
            SEM_MA_ConfBreak = SEM_MA_ConfBreak == 0 ? SEMC > MAC ? 1 : -1 : SEM_MA_ConfBreak;

            if (SEM_MA_ConfBreak == -1 && SEMC > MAC && cClose > SEMC)
            {
                SEM_MA_ConfBreak = 1;
            }
            else if (SEM_MA_ConfBreak == 1 && SEMC < MAC && cClose < SEMC)
            {
                SEM_MA_ConfBreak = -1;
            }

            cParam.SEM_MA = SEM_MA;
            cParam.SEM_Trend = SEM_Trend;
            cParam.SEM_Long_Trend = SEM_Long_Trend;
            cParam.SEM_Short_Trend = SEM_Short_Trend;
            cParam.SEM_MA_ConfBreak = SEM_MA_ConfBreak;

           out(0,SEM_MA);
           out(1,SEM_Trend);
           out(2,SEM_Long_Trend);
           out(3,SEM_Short_Trend);
           out(4,cParam.SEM_MA_ConfBreak);
        }
};
