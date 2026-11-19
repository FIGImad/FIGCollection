#pragma once
#include "static_rules.hpp"
namespace fig::l2 {
struct PositionState {
    double Side{};
    double trigger_DL1{};
    double basicTrigger_DL1{};
    double trigger_H{};
    double trigger_L{};
    double firsttime{};
    double L2_MAC_SupRes{};
    double C2_MAC_SupRes_Local{};
    double L2_MAC_SupRes_Reset{};
    double SEML2_MAL2_Reset{};
    double C1_C5_pivot_reset{};
    double L2_Pivot_Status{};
    double SideCounter{};
    double C5_MA_SEM_SUPRES{};
    double C3_FLAG{};
    double C2_SEM_Cont{};
    double short_trigger_1{};
    double C21_LB2_MA{};
    double SupRes_touch{};
    double C1_SEM_LB1{};
    double C4_SEM_MAC2_Rank{};
    double L2_L1_MA_Conf{};
    double C1_LB2C13_confirm{};
    double C5_Odd_Stage{};
    double L2_C1LB2_Break{};
    double L2_C1_C5_Pattern{};
    double C5UB2_C5UB1{};
    double C2UB1_C2MAC{};
    double C3UB2_C3MAC{};
    double C1LB1_reset{};
    double C2_LLB2_stop{};
    double C21_SEMLB1LB2_Stage{};
    double C5SEM_LB2C13C21_conf{};
    double C5_SEM_LB2_Status{};
};
template<class Bar> Context position_inputs(const Bar& c,const Bar& p) { Context ctx{};
    ctx.cHigh=c.high; ctx.cLow=c.low; ctx.cClose=c.close;
    ctx.MAC1 = static_cast<double>(c.get("MAC1"));
    ctx.MAC13 = static_cast<double>(c.get("MAC13"));
    ctx.MAC2 = static_cast<double>(c.get("MAC2"));
    ctx.MAC21 = static_cast<double>(c.get("MAC21"));
    ctx.MAC3 = static_cast<double>(c.get("MAC3"));
    ctx.MAC4 = static_cast<double>(c.get("MAC4"));
    ctx.MAC5 = static_cast<double>(c.get("MAC5"));
    ctx.MAC8 = static_cast<double>(c.get("MAC8"));
    ctx.MAC34 = static_cast<double>(c.get("MAC34"));
    ctx.MAC55 = static_cast<double>(c.get("MAC55"));
    ctx.MAC89 = static_cast<double>(c.get("MAC89"));
    ctx.MAL1 = static_cast<double>(c.get("MAL1"));
    ctx.MAL2 = static_cast<double>(c.get("MAL2"));
    ctx.MAL3 = static_cast<double>(c.get("MAL3"));
    ctx.SEMC1 = static_cast<double>(c.get("SEMC1"));
    ctx.SEMC13 = static_cast<double>(c.get("SEMC13"));
    ctx.SEMC34 = static_cast<double>(c.get("SEMC34"));
    ctx.SEMC2 = static_cast<double>(c.get("SEMC2"));
    ctx.SEMC21 = static_cast<double>(c.get("SEMC21"));
    ctx.SEMC3 = static_cast<double>(c.get("SEMC3"));
    ctx.SEMC4 = static_cast<double>(c.get("SEMC4"));
    ctx.SEMC5 = static_cast<double>(c.get("SEMC5"));
    ctx.SEMC8 = static_cast<double>(c.get("SEMC8"));
    ctx.SEML1 = static_cast<double>(c.get("SEML1"));
    ctx.SEML2 = static_cast<double>(c.get("SEML2"));
    ctx.SEML3 = static_cast<double>(c.get("SEML3"));
    ctx.SEMC55 = static_cast<double>(c.get("SEMC55"));
    ctx.SEMC89 = static_cast<double>(c.get("SEMC89"));
    ctx.LB2C13 = static_cast<double>(c.get("LB2C13"));
    ctx.LB2C21 = static_cast<double>(c.get("LB2C21"));
    ctx.LB2C3 = static_cast<double>(c.get("LB2C3"));
    ctx.LB2C4 = static_cast<double>(c.get("LB2C4"));
    ctx.LB2C5 = static_cast<double>(c.get("LB2C5"));
    ctx.LB2C8 = static_cast<double>(c.get("LB2C8"));
    ctx.LB2L1 = static_cast<double>(c.get("LB2L1"));
    ctx.LB2L2 = static_cast<double>(c.get("LB2L2"));
    ctx.LB2C34 = static_cast<double>(c.get("LB2C34"));
    ctx.LB2C89 = static_cast<double>(c.get("LB2C89"));
    ctx.UBC1 = static_cast<double>(c.get("UBC1"));
    ctx.UBL1 = static_cast<double>(c.get("UBL1"));
    ctx.LBC1 = static_cast<double>(c.get("LBC1"));
    ctx.LBC13 = static_cast<double>(c.get("LBC13"));
    ctx.LBC34 = static_cast<double>(c.get("LBC34"));
    ctx.LBC89 = static_cast<double>(c.get("LBC89"));
    ctx.LBC2 = static_cast<double>(c.get("LBC2"));
    ctx.LBC21 = static_cast<double>(c.get("LBC21"));
    ctx.LBC3 = static_cast<double>(c.get("LBC3"));
    ctx.LBC4 = static_cast<double>(c.get("LBC4"));
    ctx.LBC5 = static_cast<double>(c.get("LBC5"));
    ctx.LBC8 = static_cast<double>(c.get("LBC8"));
    ctx.LBL2 = static_cast<double>(c.get("LBL2"));
    ctx.UB2C1 = static_cast<double>(c.get("UB2C1"));
    ctx.UB2C2 = static_cast<double>(c.get("UB2C2"));
    ctx.UB2C5 = static_cast<double>(c.get("UB2C5"));
    ctx.UBC13 = static_cast<double>(c.get("UBC13"));
    ctx.UBC2 = static_cast<double>(c.get("UBC2"));
    ctx.UBC3 = static_cast<double>(c.get("UBC3"));
    ctx.UBC4 = static_cast<double>(c.get("UBC4"));
    ctx.UBC5 = static_cast<double>(c.get("UBC5"));
    ctx.UBC7 = static_cast<double>(c.get("UBC7"));
    ctx.UBC8 = static_cast<double>(c.get("UBC8"));
    ctx.UBC9 = static_cast<double>(c.get("UBC9"));
    ctx.UBH2 = static_cast<double>(c.get("UBH2"));
    ctx.UBC21 = static_cast<double>(c.get("UBC21"));
    ctx.UBL2 = static_cast<double>(c.get("UBL2"));
    ctx.UB2C13 = static_cast<double>(c.get("UB2C13"));
    ctx.UB2C21 = static_cast<double>(c.get("UB2C21"));
    ctx.UB2C3 = static_cast<double>(c.get("UB2C3"));
    ctx.UB2C8 = static_cast<double>(c.get("UB2C8"));
    ctx.UB2C4 = static_cast<double>(c.get("UB2C4"));
    ctx.C13_SEMTrend = static_cast<double>(c.get("C13_SEMTrend"));
    ctx.C3_SEMTrend = static_cast<double>(c.get("C3_SEMTrend"));
    ctx.C1_C2_S_Cont_MAC = static_cast<double>(c.get("C1_C2_S_CONT_MAC"));
    ctx.C1_C3_S_Cont_MAC = static_cast<double>(c.get("C1_C3_S_CONT_MAC"));
    ctx.L1_C3_S_cont_MAC = static_cast<double>(c.get("L1_C3_S_CONT_MAC"));
    ctx.C1_C5_Conf_SEMs = static_cast<int>(c.get("C1_C5_CONF_SEMS"));
    ctx.C1_C5_LLB2_Cont_UB1 = static_cast<int>(c.get("C1_C5_LLB2_CONT_UB1"));
    ctx.C1_C5_S_Cont_LB1 = static_cast<double>(c.get("C1_C5_S_CONT_LB1"));
    ctx.C3_C13_S_Cont_LB1 = static_cast<double>(c.get("C3_C13_S_CONT_LB1"));
    ctx.C1_C5_S_Cont_LB2 = static_cast<double>(c.get("C1_C5_S_CONT_LB2"));
    ctx.C1_MAC_Pivot_Trend = static_cast<int>(c.get("C1_MAC_PIVOT_TREND"));
    ctx.C1_SEMShortTrend = static_cast<int>(c.get("C1_SEMShortTrend"));
    ctx.C1_SEMTrend = static_cast<double>(c.get("C1_SEMTrend"));
    ctx.C21_MajorTrend = static_cast<int>(c.get("C21_MAJORTREND"));
    ctx.C21_Pivot_Status = static_cast<int>(c.get("C21_PIVOT_STATUS"));
    ctx.C13_Pivot_Status = static_cast<int>(c.get("C13_PIVOT_STATUS"));
    ctx.C2_C3_S_Cont_MAC = static_cast<double>(c.get("C2_C3_S_CONT_MAC"));
    ctx.C2_C4_S_Cont_MAC = static_cast<double>(c.get("C2_C4_S_CONT_MAC"));
    ctx.C2_C5_Conf_MAs = static_cast<int>(c.get("C2_C5_CONF_MAS"));
    ctx.C2_C8_L_Cont_UB2 = static_cast<double>(c.get("C2_C8_L_CONT_UB2"));
    ctx.C2_MAC_Pivot_Trend = static_cast<int>(c.get("C2_MAC_PIVOT_TREND"));
    ctx.C2_Pivot_Status_Long = static_cast<int>(c.get("C2_PIVOT_STATUS_LONG"));
    ctx.C2_Pivot_Status_Odd = static_cast<int>(c.get("C2_PIVOT_STATUS_ODD"));
    ctx.C2_SEMShortTrend = static_cast<int>(c.get("C2_SEMShortTrend"));
    ctx.C2_SEMTrend = static_cast<double>(c.get("C2_SEMTrend"));
    ctx.C3_C11_L_Cont_UB2 = static_cast<double>(c.get("C3_C11_L_CONT_UB2"));
    ctx.C3_C13_Flag_Trend_Lower = static_cast<int>(c.get("C3_C13_FLAG_TREND_LOWER"));
    ctx.C3_C13_L_Cont_SEM = static_cast<double>(c.get("C3_C13_L_CONT_SEM"));
    ctx.C3_C13_L_Cont_UB2 = static_cast<double>(c.get("C3_C13_L_CONT_UB2"));
    ctx.C3_C5_L_Cont_UB1 = static_cast<double>(c.get("C3_C5_L_CONT_UB1"));
    ctx.C3_C5_S_Cont_LB1 = static_cast<double>(c.get("C3_C5_S_CONT_LB1"));
    ctx.C3_C5_S_Cont_MAC = static_cast<double>(c.get("C3_C5_S_CONT_MAC"));
    ctx.C3_C6_L_Cont_UB1 = static_cast<double>(c.get("C3_C6_L_CONT_UB1"));
    ctx.C3_C8_L_Cont_UB1 = static_cast<double>(c.get("C3_C8_L_CONT_UB1"));
    ctx.C3_C8_L_Cont_UB2 = static_cast<double>(c.get("C3_C8_L_CONT_UB2"));
    ctx.C3_C8_S_Cont_LB1 = static_cast<double>(c.get("C3_C8_S_CONT_LB1"));
    ctx.C2_C8_L_Cont_UB1 = static_cast<double>(c.get("C2_C8_L_CONT_UB1"));
    ctx.C3_MAC_Pivot_Trend = static_cast<int>(c.get("C3_MAC_PIVOT_TREND"));
    ctx.C3_SEMShortTrend = static_cast<int>(c.get("C3_SEMShortTrend"));
    ctx.C21_SEMTrend = static_cast<double>(c.get("C21_SEMTrend"));
    ctx.C5_C13_L_Cont_UB2 = static_cast<double>(c.get("C5_C13_L_CONT_UB2"));
    ctx.C5_C21_Flag_Trend_Lower = static_cast<int>(c.get("C5_C21_FLAG_TREND_LOWER"));
    ctx.C5_C2_MATrend = static_cast<int>(c.get("C5_C2_MATrend"));
    ctx.C5_C3_MATrend = static_cast<int>(c.get("C5_C3_MATrend"));
    ctx.C5_C8_S_Cont_MAC = static_cast<double>(c.get("C5_C8_S_CONT_MAC"));
    ctx.C2_C8_MAS_LB1C_Cont_MAC = static_cast<int>(c.get("C2_C8_MAS_LB1C_CONT_MAC"));
    ctx.C5_MAC_Pivot_Trend = static_cast<int>(c.get("C5_MAC_PIVOT_TREND"));
    ctx.C5_Pivot_Status = static_cast<int>(c.get("C5_PIVOT_STATUS"));
    ctx.C5_Pivot_Status_Long = static_cast<int>(c.get("C5_PIVOT_STATUS_LONG"));
    ctx.C5_Pivot_Status_Odd = static_cast<int>(c.get("C5_PIVOT_STATUS_ODD"));
    ctx.C5_SEMShortTrend = static_cast<int>(c.get("C5_SEMShortTrend"));
    ctx.C5_SEMTrend = static_cast<double>(c.get("C5_SEMTrend"));
    ctx.C4_SEMTrend = static_cast<double>(c.get("C4_SEMTrend"));
    ctx.L1_C1_S_Cont_LB1 = static_cast<double>(c.get("L1_C1_S_CONT_LB1"));
    ctx.L1_C2_S_Cont_LB1 = static_cast<double>(c.get("L1_C2_S_CONT_LB1"));
    ctx.L1_C2_S_Cont_LB2 = static_cast<double>(c.get("L1_C2_S_CONT_LB2"));
    ctx.L1_C2_S_Cont_MAC = static_cast<double>(c.get("L1_C2_S_CONT_MAC"));
    ctx.L1_C2_S_Cont_SEM = static_cast<double>(c.get("L1_C2_S_CONT_SEM"));
    ctx.L1_C3_S_Cont_LB1 = static_cast<double>(c.get("L1_C3_S_CONT_LB1"));
    ctx.L1_C3_S_Cont_LB2 = static_cast<double>(c.get("L1_C3_S_CONT_LB2"));
    ctx.L2_MAC_Pivot_Trend = static_cast<int>(c.get("L2_MAC_PIVOT_TREND"));
    ctx.L2_MAT = static_cast<int>(c.get("L2_MAT"));
    ctx.pC2_SEMTrend = static_cast<double>(p.get("C2_SEMTrend"));
    ctx.pC5_MAC_Pivot_Trend = static_cast<int>(p.get("C5_MAC_PIVOT_TREND"));
    ctx.C1_MAC_SupRes = static_cast<double>(c.get("C1_MAC_SUPRES"));
    ctx.C2_MAC_SupRes = static_cast<double>(c.get("C2_MAC_SUPRES"));
    ctx.C3_MAC_SupRes = static_cast<double>(c.get("C3_MAC_SUPRES"));
    ctx.C5_MAC_SupRes = static_cast<double>(c.get("C5_MAC_SUPRES"));
    ctx.L1_MAC_SupRes = static_cast<double>(c.get("L1_MAC_SUPRES"));
    ctx.L2_MAC_SupRes = static_cast<double>(c.get("L2_MAC_SUPRES"));
    ctx.pC1_MAC_SupRes = static_cast<double>(p.get("C1_MAC_SUPRES"));
    ctx.pC2_MAC_SupRes = static_cast<double>(p.get("C2_MAC_SUPRES"));
    ctx.pC5_MAC_SupRes = static_cast<double>(p.get("C5_MAC_SUPRES"));
    ctx.pL2_MAC_SupRes = static_cast<double>(p.get("L2_MAC_SUPRES"));
    ctx.C8_SEMTrend = static_cast<double>(c.get("C8_SEMTrend"));
    ctx.C1_UBLB2_Dir = static_cast<int>(c.get("C1UBLBDir2Dir"));
    ctx.C21_UBLB1_Dir = static_cast<int>(c.get("C21UBLBDirDir"));
    ctx.C21_UBLB2_Dir = static_cast<int>(c.get("C21UBLBDir2Dir"));
    ctx.C2_UBLB1_Dir = static_cast<int>(c.get("C2UBLBDirDir"));
    ctx.C2_UBLB2_Dir = static_cast<int>(c.get("C2UBLBDir2Dir"));
    ctx.C3_UBLB1_Dir = static_cast<int>(c.get("C3UBLBDirDir"));
    ctx.C4_UBLB1_Dir = static_cast<int>(c.get("C4UBLBDirDir"));
    ctx.C4_UBLB2_Dir = static_cast<int>(c.get("C4UBLBDir2Dir"));
    ctx.C5_UBLB1_Dir = static_cast<int>(c.get("C5UBLBDirDir"));
    ctx.C5_UBLB2_Dir = static_cast<int>(c.get("C5UBLBDir2Dir"));
    ctx.C8_UBLB1_Dir = static_cast<int>(c.get("C8UBLBDirDir"));
    ctx.C8_UBLB2_Dir = static_cast<int>(c.get("C8UBLBDir2Dir"));
    ctx.L1_UBLB1_Dir = static_cast<int>(c.get("L1UBLBDirDir"));
    ctx.pC1_UBLB2_Dir = static_cast<int>(p.get("C1UBLBDir2Dir"));
    ctx.pL1_UBLB2_Dir = static_cast<int>(p.get("L1UBLBDir2Dir"));
    ctx.C13_UBLB1_Dir = static_cast<int>(c.get("C13UBLBDirDir"));
    ctx.pC1_UBLB1_Dir = static_cast<int>(p.get("C1UBLBDirDir"));
    ctx.C3_SEM_MA_ConfBreak = static_cast<int>(c.get("C3_SEM_MA_ConfBreak"));
    ctx.C8_SEM_MA_ConfBreak = static_cast<int>(c.get("C8_SEM_MA_ConfBreak"));
    ctx.C6_C21_Lower = static_cast<double>(c.get("C6_C21_Lower"));
    ctx.C6_C21_Upper = static_cast<double>(c.get("C6_C21_Upper"));
    ctx.C4_C12_Lower = static_cast<double>(c.get("C4_C12_Lower"));
    ctx.pdiVal = static_cast<double>(c.get("ADXFast_PDI"));
    ctx.ndiVal = static_cast<double>(c.get("ADXFast_NDI"));
    ctx.pLBC1 = static_cast<double>(p.get("LBC1"));
    ctx.pUBC3 = static_cast<double>(p.get("UBC3"));
    ctx.C2_C5_LLB2_Cont_MAC = static_cast<int>(c.get("C2_C5_LLB2_CONT_MAC"));
    ctx.pC2_C5_LLB2_Cont_MAC = static_cast<int>(p.get("C2_C5_LLB2_CONT_MAC"));
    ctx.LB2C2 = static_cast<double>(c.get("LB2C2"));
    ctx.C3_C5_LLB2_Cont_MAC = static_cast<int>(c.get("C3_C5_LLB2_CONT_MAC"));
    ctx.LB2C1 = static_cast<double>(c.get("LB2C1"));
    ctx.C2_C8_S_Cont_MAC = static_cast<double>(c.get("C2_C8_S_CONT_MAC"));
    ctx.C13_UBLB2_Dir = static_cast<int>(c.get("C13UBLBDir2Dir"));
    ctx.C3_UBLB2_Dir = static_cast<int>(c.get("C3UBLBDir2Dir"));
    ctx.C5_C13_S_Cont_MAC = static_cast<double>(c.get("C5_C13_S_CONT_MAC"));
    ctx.C3_L1_S_cont_MAC = c.get("C3_L1_S_cont_MAC");
    return ctx;
}
template<class Bar> RuleBar predicate_inputs(const Bar& c) { RuleBar out{}; out.Low=c.low; out.High=c.high; out.Close=c.close; out.Open=c.open;
    out.StudySEM__C1=c.get("SEMC1");
    out.StudySEM__L1=c.get("SEML1");
    out.StudySEM__L2=c.get("SEML2");
    out.StudyMA__L2=c.get("MAL2");
    out.StudySEM__C5=c.get("SEMC5");
    out.StudyBB__C1_2_UB=c.get("UB2C1");
    out.StudyBB__C1_1_UB=c.get("UBC1");
    out.StudySEM__C3=c.get("SEMC3");
    out.StudyBB__C2_1_UB=c.get("UBC2");
    out.StudyBB__C3_1_UB=c.get("UBC3");
    out.StudyMA__L3=c.get("MAL3");
    out.StudySEM__C2=c.get("SEMC2");
    out.StudySEM__C4=c.get("SEMC4");
    out.StudyMA__L1=c.get("MAL1");
    out.StudyMA__C3=c.get("MAC3");
    out.StudyMA__C1=c.get("MAC1");
    out.StudyMA__C5=c.get("MAC5");
    out.StudyBB__C4_1_LB=c.get("LBC4");
    out.StudyBB__C3_1_LB=c.get("LBC3");
    out.StudyBB__C4_2_LB=c.get("LB2C4");
    out.StudyBB__C5_2_LB=c.get("LB2C5");
    out.StudyBB__C2_1_LB=c.get("LBC2");
    out.StudyBB__C3_2_LB=c.get("LB2C3");
    out.StudyMA__C2=c.get("MAC2");
    out.StudySEM__C8=c.get("SEMC8");
    out.StudyBB__C8_1_UB=c.get("UBC8");
    out.StudySEM__C13=c.get("SEMC13");
    out.StudyBB__C1_1_LB=c.get("LBC1");
    out.StudyBB__C5_2_UB=c.get("UB2C5");
    out.StudyBB__C5_1_LB=c.get("LBC5");
    out.StudyBB__C8_2_LB=c.get("LB2C8");
    out.StudyBB__C13_2_LB=c.get("LB2C13");
    out.StudyBB__C5_1_UB=c.get("UBC5");
    out.StudyCycleTrendEx__C1_SEMShortTrend=c.get("C1_SEMShortTrend");
    out.StudyBB__C2_2_UB=c.get("UB2C2");
    out.StudySEM__C21=c.get("SEMC21");
    out.StudyCycleTrendEx__C5_SEMTrend=c.get("C5_SEMTrend");
    return out;
}
inline void reset_switches(PositionState& s,const PositionState& prev, Context& ctx, int signal) {
    s.C2_MAC_SupRes_Local=ctx.C2_MAC_SupRes;
s.trigger_H = s.trigger_H == 0 ? ctx.cHigh : s.trigger_H;
            s.trigger_L = s.trigger_L == 0 ? ctx.cLow : s.trigger_L;
            if (s.basicTrigger_DL1 == 0)
            {
                s.trigger_H = ctx.cHigh;
                s.trigger_L = ctx.cLow;
            }
            else
            {
                s.trigger_H = ctx.cHigh > prev.trigger_H ? ctx.cHigh : prev.trigger_H;
                s.trigger_L = ctx.cLow < prev.trigger_L ? ctx.cLow : prev.trigger_L;
                if (s.trigger_H > prev.trigger_H)
                {
                    s.trigger_L = ctx.cLow;
                }
            }

            if (s.C3_FLAG == 0 && ctx.MAC2 > ctx.MAC3 && ctx.MAC1 > ctx.MAC3 && ctx.MAL1 > ctx.MAC3 && ctx.MAL2 > ctx.MAC3 && ctx.SEMC3 > ctx.MAC3 && ctx.cClose > ctx.MAL2)
            {
                s.C3_FLAG = 1;
            }

            if (s.C3_FLAG == 1 && ctx.MAC2 < ctx.MAC3 && ctx.MAC1 < ctx.MAC3 && ctx.MAL1 < ctx.MAC3 && ctx.MAL2 < ctx.MAC3 && ctx.SEMC3 < ctx.MAC3 && ctx.cClose < ctx.MAL2)
            {
                s.C3_FLAG = 0;
            }

            if (s.C2_SEM_Cont != 0 && ctx.pC2_SEMTrend == 0 && ctx.C2_SEMTrend != 0)
            {
                s.C2_SEM_Cont = 0;
            }

            if (s.C2_SEM_Cont == 0 && ctx.C2_SEMTrend == 0 && ctx.MAL3 < ctx.MAL2)
            {
                s.C2_SEM_Cont = 0.1;
            }

            if (s.C2_SEM_Cont == 0.1 && ctx.C2_SEMTrend == 0 && ctx.MAL3 > ctx.MAL2)
            {
                s.C2_SEM_Cont = 1;
            }

            if (s.C21_LB2_MA == 1 && ctx.cHigh >= ctx.MAC21)
            {
                s.C21_LB2_MA = 0;
            }

            if (s.C21_LB2_MA == 0 && ctx.cLow <= ctx.LB2C21)
            {
                s.C21_LB2_MA = 1;
            }

            if (s.SupRes_touch == 1 && ctx.cHigh >= ctx.C2_MAC_SupRes)
            {
                s.SupRes_touch = 0;
            }

            if (s.SupRes_touch == 0 && ctx.C2_MAC_Pivot_Trend == -1 && ctx.C2_MAC_SupRes != ctx.pC2_MAC_SupRes)
            {
                s.SupRes_touch = 1;
            }

            if (s.C1_SEM_LB1 == 1 && ctx.SEMC1 > ctx.MAC1)
            {
                s.C1_SEM_LB1 = 0;
            }

            if (s.C1_SEM_LB1 == 0 && ctx.SEMC1 < ctx.LBC1 && ctx.cClose < ctx.SEMC1)
            {
                s.C1_SEM_LB1 = 1;
            }

            if (s.C4_SEM_MAC2_Rank > 0 && ctx.MAC2 > ctx.MAC4 && ctx.SEMC4 > ctx.MAC4)
            {
                s.C4_SEM_MAC2_Rank = 0;
            }

            if (s.C4_SEM_MAC2_Rank == 0 && ctx.SEMC4 < ctx.MAC4 && ctx.MAC2 > ctx.MAC4)
            {
                s.C4_SEM_MAC2_Rank = 1;
            }

            if (s.C4_SEM_MAC2_Rank == 0 && ctx.SEMC4 < ctx.MAC4 && ctx.MAC2 < ctx.MAC4)
            {
                s.C4_SEM_MAC2_Rank = 2;
            }

            s.L2_L1_MA_Conf = s.L2_L1_MA_Conf == 0 ? ctx.MAL2 > ctx.MAL1 ? 1 : -1 : s.L2_L1_MA_Conf;
            if (s.L2_L1_MA_Conf == 1 && ctx.MAL2 < ctx.MAL1 && ctx.cHigh < ctx.MAL2)
            {
                s.L2_L1_MA_Conf = -1;
            }

            if (s.L2_L1_MA_Conf == -1 && ctx.MAL2 > ctx.MAL1 && ctx.cLow > ctx.MAL2)
            {
                s.L2_L1_MA_Conf = 1;
            }

            
            if (s.C5_Odd_Stage != 0 && ctx.C5_Pivot_Status_Odd == 0)
            {
                s.C5_Odd_Stage = 0;
            }

            if (s.C5_Odd_Stage == 0 && ctx.C5_Pivot_Status_Odd > 0)
            {
                s.C5_Odd_Stage = -1;
            }

            if (s.C5_Odd_Stage == -1 && (ctx.SEMC1 < ctx.LB2C5 || ctx.MAL3 < ctx.LB2C5) && ctx.cHigh < ctx.LB2C5)
            {
                s.C5_Odd_Stage = 1;
            }

            if (s.C5_Odd_Stage == 0.5 && (ctx.SEMC1 < ctx.LB2C5 || ctx.MAL3 < ctx.LB2C5) && ctx.cHigh < ctx.LB2C5)
            {
                s.C5_Odd_Stage = 1;
            }

            if (s.C5_Odd_Stage == 1 && ctx.SEMC1 > ctx.MAC1 && ctx.cHigh >= ctx.MAC5)
            {
                s.C5_Odd_Stage = 0.5;
            }

            
            if (s.L2_C1LB2_Break == 1 && ctx.cHigh >= ctx.MAC1)
            {
                s.L2_C1LB2_Break = 0;
            }

            if (s.L2_C1LB2_Break == 0 && ctx.MAL2 < ctx.LBC1)
            {
                s.L2_C1LB2_Break = 1;
            }

            
            if (s.L2_C1_C5_Pattern != 0 && ctx.MAC1 < ctx.SEMC5 && ctx.MAL2 < ctx.SEMC5)
            {
                s.L2_C1_C5_Pattern = 0;
            }

            if (s.L2_C1_C5_Pattern == 0 && ctx.MAL2 > ctx.SEMC5 && ctx.MAC1 > ctx.SEMC5 && ctx.SEMC5 > ctx.UBC5 && ctx.MAL2 > ctx.MAL1 && ctx.MAL1 > ctx.MAC1 && ctx.cLow > ctx.MAL2)
            {
                s.L2_C1_C5_Pattern = 1;
            }

            if (s.L2_C1_C5_Pattern == 0 && ctx.MAL2 > ctx.UBC2 && ctx.MAC1 > ctx.UBC3 && ctx.SEMC5 > ctx.UBC5 && ctx.MAL2 > ctx.MAC1)
            {
                s.L2_C1_C5_Pattern = 1;
            }

            if (s.L2_C1_C5_Pattern == 1 && ctx.MAL2 < ctx.SEMC5 && ctx.MAC1 > ctx.SEMC5)
            {
                s.L2_C1_C5_Pattern = -1;
            }

            
            if (s.C5UB2_C5UB1 == -1 && ctx.cLow <= ctx.UBC5)
            {
                s.C5UB2_C5UB1 = 0;
            }

            if (s.C5UB2_C5UB1 == 0 && ctx.cHigh >= ctx.UB2C5)
            {
                s.C5UB2_C5UB1 = -1;
            }

            if (s.C2UB1_C2MAC == -1 && ctx.cLow <= ctx.MAC2)
            {
                s.C2UB1_C2MAC = 0;
            }

            if (s.C2UB1_C2MAC == 0 && ctx.cHigh >= ctx.UBC2)
            {
                s.C2UB1_C2MAC = -1;
            }

            
            if (s.C3UB2_C3MAC == -1 && ctx.cLow <= ctx.MAC3)
            {
                s.C3UB2_C3MAC = 0;
            }

            if (s.C3UB2_C3MAC == 0 && ctx.cHigh >= ctx.UB2C3)
            {
                s.C3UB2_C3MAC = -1;
            }

            if (s.C1LB1_reset == -1 && ctx.cLow <= ctx.LBC1)
            {
                s.C1LB1_reset = 0;
            }

            if (s.C1LB1_reset == 0 && ctx.LBC1 >= ctx.UBC3 && ctx.pLBC1 < ctx.pUBC3)
            {
                s.C1LB1_reset = -1;
            }

            if (s.C2_LLB2_stop == -1 && ctx.C2_C5_LLB2_Cont_MAC == 0 && ctx.pC2_C5_LLB2_Cont_MAC == 1)
            {
                s.C2_LLB2_stop = 0;
            }

            if (s.C2_LLB2_stop == -1 && ctx.C2_C5_LLB2_Cont_MAC == 0 && ctx.SEMC2 < ctx.LB2C5 && ctx.cClose < ctx.SEMC2)
            {
                s.C2_LLB2_stop = 0;
            }

            if (s.C2_LLB2_stop == 0 && ctx.SEMC2 < ctx.LB2C5 && ctx.cHigh >= ctx.MAC2)
            {
                s.C2_LLB2_stop = -1;
            }

            
            if (s.C21_SEMLB1LB2_Stage != 0 && ctx.SEMC21 > ctx.MAC21 && ctx.cClose > ctx.SEMC21)
            {
                s.C21_SEMLB1LB2_Stage = 0;
            }

            if (s.C21_SEMLB1LB2_Stage == 0 && ctx.SEMC21 < ctx.MAC21 && ctx.cClose < ctx.SEMC21)
            {
                s.C21_SEMLB1LB2_Stage = -1;
            }

            if (s.C21_SEMLB1LB2_Stage == -1 && ctx.cLow <= ctx.LBC21)
            {
                s.C21_SEMLB1LB2_Stage = 1;
            }

            if (s.C21_SEMLB1LB2_Stage == 1 && ctx.cLow <= ctx.LB2C21)
            {
                s.C21_SEMLB1LB2_Stage = 2;
            }

            if (s.C1_LB2C13_confirm == 0 && ctx.MAC1 < ctx.LB2C13 && ctx.MAL2 < ctx.LB2C13 && ctx.SEML2 < ctx.LB2C13 && ctx.cClose < ctx.MAC1)
            {
                s.C1_LB2C13_confirm = -1;
            }

            if (s.C1_LB2C13_confirm == -1 && ctx.MAC1 > ctx.LB2C13)
            {
                s.C1_LB2C13_confirm = 0;
            }

            
            if (s.C5_SEM_LB2_Status == 0 && ctx.SEMC5 > ctx.UBC5 && ctx.cHigh >= ctx.UB2C5)
            {
                s.C5_SEM_LB2_Status = -1;
            }

            if (s.C5_SEM_LB2_Status == -1 && ctx.SEMC5 < ctx.UBC5)
            {
                s.C5_SEM_LB2_Status = 0;
            }

            
            if (s.C5SEM_LB2C13C21_conf == 0 && ctx.SEMC5 < ctx.LB2C13 && ctx.SEMC5 < ctx.LB2C21 && ctx.cClose < ctx.SEMC5)
            {
                s.C5SEM_LB2C13C21_conf = -1;
            }

            if (s.C5SEM_LB2C13C21_conf == -1 && (ctx.SEMC5 > ctx.LB2C13 || ctx.SEMC5 > ctx.LB2C21))
            {
                s.C5SEM_LB2C13C21_conf = 0;
            }

            if (s.short_trigger_1 != 0 && s.trigger_DL1 == 0)
            {
                s.short_trigger_1 = 0;
            }

            if (s.short_trigger_1 == 0 && (s.trigger_DL1 == -1.978 || s.trigger_DL1 == -1.968) && ctx.cLow > ctx.SEMC1 && ctx.cLow > ctx.SEMC2 && ctx.cLow > ctx.SEMC3 && ctx.cLow > ctx.SEMC5 && ctx.cLow > ctx.SEML2)
            {
                s.short_trigger_1 = -0.1;
            }

            if (s.short_trigger_1 == -0.1 && ctx.cHigh < ctx.SEML2)
            {
                s.short_trigger_1 = -1;
            }

            if (s.C5_MA_SEM_SUPRES != 0 && ctx.C5_MAC_Pivot_Trend == 1 && ctx.pC5_MAC_Pivot_Trend == -1)
            {
                s.C5_MA_SEM_SUPRES = 0;
            }

            if (s.C5_MA_SEM_SUPRES != 0 && ctx.C5_MAC_SupRes != ctx.pC5_MAC_SupRes)
            {
                s.C5_MA_SEM_SUPRES = 0;
            }

            if (s.C5_MA_SEM_SUPRES == 0 && ctx.C5_MAC_Pivot_Trend == 1 && ctx.SEMC5 < ctx.MAC5 && ctx.SEMC5 > ctx.C5_MAC_SupRes)
            {
                s.C5_MA_SEM_SUPRES = -1;
            }

            if (s.C5_MA_SEM_SUPRES == -1 && ctx.SEMC5 < ctx.C5_MAC_SupRes)
            {
                s.C5_MA_SEM_SUPRES = 0.1;
            }

            if (s.L2_MAC_SupRes_Reset == 1 && ctx.C2_MAC_Pivot_Trend == 1 && s.C2_MAC_SupRes_Local > prev.C2_MAC_SupRes_Local)
            {
                s.L2_MAC_SupRes_Reset = 0;
            }

            if (s.L2_MAC_SupRes_Reset == 1 && ctx.C2_MAC_Pivot_Trend == -1)
            {
                s.L2_MAC_SupRes_Reset = 0;
            }

            if (s.L2_MAC_SupRes_Reset == 0 && ctx.C2_MAC_Pivot_Trend == 1 && ctx.L2_MAC_Pivot_Trend == -1)
            {
                s.L2_MAC_SupRes_Reset = 1;
            }

            if (s.L2_MAC_SupRes_Reset == 0 && ctx.C2_MAC_Pivot_Trend == 1 && ctx.MAL2 < ctx.L2_MAC_SupRes)
            {
                s.L2_MAC_SupRes_Reset = 1;
            }

            if (s.C1_C5_pivot_reset != 0 && ctx.MAC1 > ctx.MAC5 && ctx.C1_MAC_Pivot_Trend == 1 && ctx.C1_MAC_SupRes > ctx.MAC5)
            {
                s.C1_C5_pivot_reset = 0;
            }

            if (s.C1_C5_pivot_reset == 0 && ctx.SEMC5 > ctx.MAC5 && ctx.MAC1 < ctx.MAC5 && ctx.MAL2 < ctx.MAC1 && ctx.C1_MAC_SupRes > ctx.MAC5)
            {
                s.C1_C5_pivot_reset = -1;
            }

            if (s.C1_C5_pivot_reset == -1 && ctx.MAC1 < ctx.MAC5 && ctx.C1_MAC_SupRes < ctx.MAC5 && ctx.C1_MAC_SupRes < ctx.pC1_MAC_SupRes)
            {
                s.C1_C5_pivot_reset = 1;
            }

            if (s.L2_Pivot_Status == 0 && ctx.L2_MAC_Pivot_Trend == 1 && ctx.LBL2 > ctx.L2_MAC_SupRes)
            {
                s.L2_Pivot_Status = -1;
            }

            if (s.L2_Pivot_Status == -1 && ctx.L2_MAC_SupRes != ctx.pL2_MAC_SupRes)
            {
                s.L2_Pivot_Status = 0;
            }

            if (s.SEML2_MAL2_Reset == 1 && s.Side == 0 && ctx.SEML2 < ctx.MAL2 && ctx.cClose < ctx.SEML2)
            {
                s.SEML2_MAL2_Reset = 0;
            }

            if (s.SEML2_MAL2_Reset == 0 && s.Side != 0 && ctx.SEML2 > ctx.MAL2 && ctx.cClose > ctx.SEML2)
            {
                s.SEML2_MAL2_Reset = 1;
            }

            if (s.firsttime > 0 && ctx.L2_MAC_SupRes != ctx.pL2_MAC_SupRes)
            {
                s.firsttime = 0;
            }

            if (signal == 0 && ctx.cLow < prev.trigger_L)
            {
                s.basicTrigger_DL1 = 0;
                s.SideCounter = 0;
            }

            if (s.basicTrigger_DL1 == 0 && s.Side == 0)
            {
                s.SideCounter = 0;
            }

            if (s.trigger_DL1 != 0 && s.basicTrigger_DL1 == 0)
            {
                s.trigger_DL1 = 0;
            }

            
    ctx.cParam.C21_SEMLB1LB2_Stage=s.C21_SEMLB1LB2_Stage;
    ctx.cParam.C2_LLB2_stop=s.C2_LLB2_stop;
    ctx.cParam.C5SEM_LB2C13C21_conf=s.C5SEM_LB2C13C21_conf;
    ctx.cParam.C2UB1_C2MAC=s.C2UB1_C2MAC;
    ctx.cParam.C5_Odd_Stage=s.C5_Odd_Stage;
    ctx.cParam.C5UB2_C5UB1=s.C5UB2_C5UB1;
    ctx.cParam.L2_C1_C5_Pattern=s.L2_C1_C5_Pattern;
    ctx.cParam.C1LB1_reset=s.C1LB1_reset;
    ctx.cParam.C5_SEM_LB2_Status=s.C5_SEM_LB2_Status;
    ctx.cParam.L2_L1_MA_Conf=s.L2_L1_MA_Conf;
    ctx.cParam.C3UB2_C3MAC=s.C3UB2_C3MAC;
    ctx.cParam.SupRes_touch=s.SupRes_touch;
    ctx.cParam.C1_SEM_LB1=s.C1_SEM_LB1;
    ctx.cParam.C1_LB2C13_confirm=s.C1_LB2C13_confirm;
}
template<class Bar> void publish_state(Bar& bar,const PositionState& state,const Context& ctx) {
    bar.set("L2_SIDE",state.Side);
    bar.set("L2_TRIGGER_DL1",state.trigger_DL1);
    bar.set("L2_BASICTRIGGER_DL1",state.basicTrigger_DL1);
    bar.set("L2_TRIGGER_H",state.trigger_H);
    bar.set("L2_TRIGGER_L",state.trigger_L);
    bar.set("L2_FIRSTTIME",state.firsttime);
    bar.set("L2_L2_MAC_SUPRES",state.L2_MAC_SupRes);
    bar.set("L2_C2_MAC_SUPRES_LOCAL",state.C2_MAC_SupRes_Local);
    bar.set("L2_L2_MAC_SUPRES_RESET",state.L2_MAC_SupRes_Reset);
    bar.set("L2_SEML2_MAL2_RESET",state.SEML2_MAL2_Reset);
    bar.set("L2_C1_C5_PIVOT_RESET",state.C1_C5_pivot_reset);
    bar.set("L2_L2_PIVOT_STATUS",state.L2_Pivot_Status);
    bar.set("L2_SIDECOUNTER",state.SideCounter);
    bar.set("L2_C5_MA_SEM_SUPRES",state.C5_MA_SEM_SUPRES);
    bar.set("L2_C3_FLAG",state.C3_FLAG);
    bar.set("L2_C2_SEM_CONT",state.C2_SEM_Cont);
    bar.set("L2_SHORT_TRIGGER_1",state.short_trigger_1);
    bar.set("L2_C21_LB2_MA",state.C21_LB2_MA);
    bar.set("L2_SUPRES_TOUCH",state.SupRes_touch);
    bar.set("L2_C1_SEM_LB1",state.C1_SEM_LB1);
    bar.set("L2_C4_SEM_MAC2_RANK",state.C4_SEM_MAC2_Rank);
    bar.set("L2_L2_L1_MA_CONF",state.L2_L1_MA_Conf);
    bar.set("L2_C1_LB2C13_CONFIRM",state.C1_LB2C13_confirm);
    bar.set("L2_C5_ODD_STAGE",state.C5_Odd_Stage);
    bar.set("L2_L2_C1LB2_BREAK",state.L2_C1LB2_Break);
    bar.set("L2_L2_C1_C5_PATTERN",state.L2_C1_C5_Pattern);
    bar.set("L2_C5UB2_C5UB1",state.C5UB2_C5UB1);
    bar.set("L2_C2UB1_C2MAC",state.C2UB1_C2MAC);
    bar.set("L2_C3UB2_C3MAC",state.C3UB2_C3MAC);
    bar.set("L2_C1LB1_RESET",state.C1LB1_reset);
    bar.set("L2_C2_LLB2_STOP",state.C2_LLB2_stop);
    bar.set("L2_C21_SEMLB1LB2_STAGE",state.C21_SEMLB1LB2_Stage);
    bar.set("L2_C5SEM_LB2C13C21_CONF",state.C5SEM_LB2C13C21_conf);
    bar.set("L2_C5_SEM_LB2_STATUS",state.C5_SEM_LB2_Status);
    bar.set("L2_ADXBIAS",bar.adx_bias); bar.set("L2_STRENGTH",ctx.pdiVal>ctx.ndiVal?1:-1);
    bar.set("L2_LOWERMAS",std::min({ctx.MAL1,ctx.MAC1,ctx.MAC2,ctx.MAC3,ctx.MAC4,ctx.MAC5,bar.get("MAC6"),bar.get("MAC7"),ctx.MAC8}));
    bool active=false; for(const char* key : {"C6_SEMTrend","C7_SEMTrend","C8_SEMTrend","C9_SEMTrend","C10_SEMTrend","C11_SEMTrend","C12_SEMTrend","C13_SEMTrend"}) active |= bar.get(key)>=1;
    bar.set("L2_ACTIVESEMTREND",active?1:0);
}
}