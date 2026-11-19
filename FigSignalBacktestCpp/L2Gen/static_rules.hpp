// Generated from the L2Gen static trigger rules. Regenerate with generate_l2_rules.mjs.
#pragma once
#include <algorithm>
#include <vector>
namespace fig::l2 {
struct Parameters {
    double C21_SEMLB1LB2_Stage{};
    double C2_LLB2_stop{};
    double C5SEM_LB2C13C21_conf{};
    double C2UB1_C2MAC{};
    double C5_Odd_Stage{};
    double C5UB2_C5UB1{};
    double L2_C1_C5_Pattern{};
    double C1LB1_reset{};
    double C5_SEM_LB2_Status{};
    double L2_L1_MA_Conf{};
    double C3UB2_C3MAC{};
    double SupRes_touch{};
    double C1_SEM_LB1{};
    double C1_LB2C13_confirm{};
};
struct Context {
    Parameters cParam;
    double cClose{};
    double cHigh{};
    double cLow{};
    double MAC1{};
    double MAC13{};
    double MAC2{};
    double MAC21{};
    double MAC3{};
    double MAC4{};
    double MAC5{};
    double MAC8{};
    double MAC34{};
    double MAC55{};
    double MAC89{};
    double MAL1{};
    double MAL2{};
    double MAL3{};
    double SEMC1{};
    double SEMC13{};
    double SEMC34{};
    double SEMC2{};
    double SEMC21{};
    double SEMC3{};
    double SEMC4{};
    double SEMC5{};
    double SEMC8{};
    double SEML1{};
    double SEML2{};
    double SEML3{};
    double SEMC55{};
    double SEMC89{};
    double LB2C13{};
    double LB2C21{};
    double LB2C3{};
    double LB2C4{};
    double LB2C5{};
    double LB2C8{};
    double LB2L1{};
    double LB2L2{};
    double LB2C34{};
    double LB2C89{};
    double UBC1{};
    double UBL1{};
    double LBC1{};
    double LBC13{};
    double LBC34{};
    double LBC89{};
    double LBC2{};
    double LBC21{};
    double LBC3{};
    double LBC4{};
    double LBC5{};
    double LBC8{};
    double LBL2{};
    double UB2C1{};
    double UB2C2{};
    double UB2C5{};
    double UBC13{};
    double UBC2{};
    double UBC3{};
    double UBC4{};
    double UBC5{};
    double UBC7{};
    double UBC8{};
    double UBC9{};
    double UBH2{};
    double UBC21{};
    double UBL2{};
    double UB2C13{};
    double UB2C21{};
    double UB2C3{};
    double UB2C8{};
    double UB2C4{};
    double C13_SEMTrend{};
    double C3_SEMTrend{};
    double C1_C2_S_Cont_MAC{};
    double C1_C3_S_Cont_MAC{};
    double L1_C3_S_cont_MAC{};
    int C1_C5_Conf_SEMs{};
    int C1_C5_LLB2_Cont_UB1{};
    double C1_C5_S_Cont_LB1{};
    double C3_C13_S_Cont_LB1{};
    double C1_C5_S_Cont_LB2{};
    int C1_MAC_Pivot_Trend{};
    int C1_SEMShortTrend{};
    double C1_SEMTrend{};
    int C21_MajorTrend{};
    int C21_Pivot_Status{};
    int C13_Pivot_Status{};
    double C2_C3_S_Cont_MAC{};
    double C2_C4_S_Cont_MAC{};
    int C2_C5_Conf_MAs{};
    double C2_C8_L_Cont_UB2{};
    int C2_MAC_Pivot_Trend{};
    int C2_Pivot_Status_Long{};
    int C2_Pivot_Status_Odd{};
    int C2_SEMShortTrend{};
    double C2_SEMTrend{};
    double C3_C11_L_Cont_UB2{};
    int C3_C13_Flag_Trend_Lower{};
    double C3_C13_L_Cont_SEM{};
    double C3_C13_L_Cont_UB2{};
    double C3_C5_L_Cont_UB1{};
    double C3_C5_S_Cont_LB1{};
    double C3_C5_S_Cont_MAC{};
    double C3_C6_L_Cont_UB1{};
    double C3_C8_L_Cont_UB1{};
    double C3_C8_L_Cont_UB2{};
    double C3_C8_S_Cont_LB1{};
    double C2_C8_L_Cont_UB1{};
    int C3_MAC_Pivot_Trend{};
    int C3_SEMShortTrend{};
    double C21_SEMTrend{};
    double C5_C13_L_Cont_UB2{};
    int C5_C21_Flag_Trend_Lower{};
    int C5_C2_MATrend{};
    int C5_C3_MATrend{};
    double C5_C8_S_Cont_MAC{};
    int C2_C8_MAS_LB1C_Cont_MAC{};
    int C5_MAC_Pivot_Trend{};
    int C5_Pivot_Status{};
    int C5_Pivot_Status_Long{};
    int C5_Pivot_Status_Odd{};
    int C5_SEMShortTrend{};
    double C5_SEMTrend{};
    double C4_SEMTrend{};
    double L1_C1_S_Cont_LB1{};
    double L1_C2_S_Cont_LB1{};
    double L1_C2_S_Cont_LB2{};
    double L1_C2_S_Cont_MAC{};
    double L1_C2_S_Cont_SEM{};
    double L1_C3_S_Cont_LB1{};
    double L1_C3_S_Cont_LB2{};
    int L2_MAC_Pivot_Trend{};
    int L2_MAT{};
    double pC2_SEMTrend{};
    int pC5_MAC_Pivot_Trend{};
    double C1_MAC_SupRes{};
    double C2_MAC_SupRes{};
    double C3_MAC_SupRes{};
    double C5_MAC_SupRes{};
    double L1_MAC_SupRes{};
    double L2_MAC_SupRes{};
    double pC1_MAC_SupRes{};
    double pC2_MAC_SupRes{};
    double pC5_MAC_SupRes{};
    double pL2_MAC_SupRes{};
    double C8_SEMTrend{};
    int C1_UBLB2_Dir{};
    int C21_UBLB1_Dir{};
    int C21_UBLB2_Dir{};
    int C2_UBLB1_Dir{};
    int C2_UBLB2_Dir{};
    int C3_UBLB1_Dir{};
    int C4_UBLB1_Dir{};
    int C4_UBLB2_Dir{};
    int C5_UBLB1_Dir{};
    int C5_UBLB2_Dir{};
    int C8_UBLB1_Dir{};
    int C8_UBLB2_Dir{};
    int L1_UBLB1_Dir{};
    int pC1_UBLB2_Dir{};
    int pL1_UBLB2_Dir{};
    int C13_UBLB1_Dir{};
    int pC1_UBLB1_Dir{};
    int C3_SEM_MA_ConfBreak{};
    int C8_SEM_MA_ConfBreak{};
    double C3_L1_S_cont_MAC{};
    double C6_C21_Lower{};
    double C6_C21_Upper{};
    double C4_C12_Lower{};
    double pdiVal{};
    double ndiVal{};
    double pLBC1{};
    double pUBC3{};
    int C2_C5_LLB2_Cont_MAC{};
    int pC2_C5_LLB2_Cont_MAC{};
    double LB2C2{};
    int C3_C5_LLB2_Cont_MAC{};
    double LB2C1{};
    double C2_C8_S_Cont_MAC{};
    int C13_UBLB2_Dir{};
    int C3_UBLB2_Dir{};
    double C5_C13_S_Cont_MAC{};
};
struct RuleBar { double Low{}, High{}, Open{}, Close{};
    double StudySEM__C1{};
    double StudySEM__L1{};
    double StudySEM__L2{};
    double StudyMA__L2{};
    double StudySEM__C5{};
    double StudyBB__C1_2_UB{};
    double StudyBB__C1_1_UB{};
    double StudySEM__C3{};
    double StudyBB__C2_1_UB{};
    double StudyBB__C3_1_UB{};
    double StudyMA__L3{};
    double StudySEM__C2{};
    double StudySEM__C4{};
    double StudyMA__L1{};
    double StudyMA__C3{};
    double StudyMA__C1{};
    double StudyMA__C5{};
    double StudyBB__C4_1_LB{};
    double StudyBB__C3_1_LB{};
    double StudyBB__C4_2_LB{};
    double StudyBB__C5_2_LB{};
    double StudyBB__C2_1_LB{};
    double StudyBB__C3_2_LB{};
    double StudyMA__C2{};
    double StudySEM__C8{};
    double StudyBB__C8_1_UB{};
    double StudySEM__C13{};
    double StudyBB__C1_1_LB{};
    double StudyBB__C5_2_UB{};
    double StudyBB__C5_1_LB{};
    double StudyBB__C8_2_LB{};
    double StudyBB__C13_2_LB{};
    double StudyBB__C5_1_UB{};
    double StudyCycleTrendEx__C1_SEMShortTrend{};
    double StudyBB__C2_2_UB{};
    double StudySEM__C21{};
    double StudyCycleTrendEx__C5_SEMTrend{};
};
struct RuleFrame { bool has_previous{}; RuleBar current, previous; };
using Predicate = bool (*)(const RuleFrame&, double&);
struct Trigger { double value, side; Predicate start_rule; Predicate stop_rule; bool require_zero; std::vector<Trigger> side_candidates{}; };
inline Trigger WithSideCandidates(Trigger first, Trigger second) { auto result=first; result.side_candidates={first,second}; return result; }
inline double minimum(double a,double b) { return std::min(a,b); }
inline double maximum(double a,double b) { return std::max(a,b); }
inline bool StartRule_4_9697(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEMC1 && cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_4_9696(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEMC1 && cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_4_9695(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEMC1;
    }
inline bool StartRule_4_9693(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double pLow = frame.previous.Low;
        double pMAL2 = frame.previous.StudyMA__L2;
        double pSEML2 = frame.previous.StudySEM__L2;
        return pLow <= pMAL2 && pSEML2 > pMAL2;
    }
inline bool StartRule_4_9692(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC5 = frame.current.StudySEM__C5;
        return cLow > SEMC5;
    }
inline bool StartRule_4_9642(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC2 = frame.current.StudyBB__C1_2_UB;
        return cHigh >= UBC2;
    }
inline bool StartRule_1_9445(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_1_9447(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_1_9448(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC3 = frame.current.StudySEM__C3;
        double UBC2 = frame.current.StudyBB__C2_1_UB;
        double UBC3 = frame.current.StudyBB__C3_1_UB;
        return cHigh > maximum(maximum(SEMC3, UBC3), UBC2);
    }
inline bool StartRule_1_9499(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2 && cLow > MAL3;
    }
inline bool StartRule_1_9846(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC3 = frame.current.StudySEM__C3;
        double SEMC5 = frame.current.StudySEM__C5;
        return (cHigh > maximum(SEMC2, SEMC3) || cHigh >= SEMC5);
    }
inline bool StartRule_4_0145(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_4_0146(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_4_0197(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_4_0247(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        return cHigh >= SEMC5;
    }
inline bool StartRule_4_0248(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        return cHigh >= SEMC5;
    }
inline bool StartRule_4_0548(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cClose > UBC1;
    }
inline bool StartRule_4_0699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double SEMC1 = frame.current.StudySEM__C1;
        return cClose > SEMC1;
    }
inline bool StartRule_4_0898(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC4 = frame.current.StudySEM__C4;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        if (SEMC2 > SEMC4)
        {
            if (cLow > SEML1 && cLow > SEML2)
            {
                return true;
            }
        }

        if (SEMC2 <= SEMC4)
        {
            if (cLow > SEMC2 && cLow > SEML1 && cLow > SEML2)
            {
                return true;
            }
        }

        return false;
    }
inline bool StartRule_4_0899(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEMC1 && cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_4_2799(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2 && cLow > MAL3;
    }
inline bool StartRule_4_2899(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1 && cLow > MAL1;
    }
inline bool StartRule_4_2998(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_3291(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1;
    }
inline bool StartRule_4_3292(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_3294(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1;
    }
inline bool StartRule_4_3295(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return (SEML2 < MAL2 || SEML1 < MAL2 || MAL3 < MAL2);
    }
inline bool StartRule_4_3296(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        if (SEML1 < SEMC1 && SEML2 < SEMC1)
        {
            if (cLow > SEML1 && cLow > SEML2)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_4_3297(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        if (SEML1 < SEMC1 && SEML2 < SEMC1)
        {
            if (cLow > SEML1 && cLow > SEML2)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_4_3298(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        return cLow > MAL1;
    }
inline bool StartRule_4_3349(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double MAC3 = frame.current.StudyMA__C3;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1 && cHigh < MAC3;
    }
inline bool StartRule_4_3399(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAL1 = frame.current.StudyMA__L1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return (SEML2 < MAL1 || SEML1 < MAL1);
    }
inline bool StartRule_4_3494(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAC1 = frame.current.StudyMA__C1;
        double MAC5 = frame.current.StudyMA__C5;
        if (MAC1 < MAC5)
        {
            if (cLow > MAC1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_4_3496(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
    }
inline bool StartRule_4_3499(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
    }
inline bool StartRule_4_3598(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > MAL3 && cLow > SEML2 && cLow > SEML1;
    }
inline bool StartRule_4_3749(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cClose >= UBC1;
    }
inline bool StartRule_4_4797(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1 && cLow > MAL3;
    }
inline bool StartRule_4_4798(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1 && cLow > MAL3;
    }
inline bool StartRule_4_5496(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEMC4 = frame.current.StudySEM__C4;
        double SEMC5 = frame.current.StudySEM__C5;
        return SEMC4 > SEMC5;
    }
inline bool StartRule_4_5499(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEMC4 = frame.current.StudySEM__C4;
        double SEMC5 = frame.current.StudySEM__C5;
        return SEMC4 > SEMC5;
    }
inline bool StartRule_4_5648(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC3 = frame.current.StudySEM__C3;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return UBC1 > SEMC3 && cHigh >= UBC1;
    }
inline bool StartRule_4_5698(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1 && cLow > MAL3;
    }
inline bool StartRule_4_5699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1 && cLow > MAL3;
    }
inline bool StartRule_4_5749(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_4_5993(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_5995(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL3;
    }
inline bool StartRule_4_5998(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL3;
    }
inline bool StartRule_4_6592(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        return cLow > MAL1;
    }
inline bool StartRule_4_6593(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_6595(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_6597(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_6598(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_6897_Negative(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEML1 = frame.current.StudySEM__L1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        if (counter == 0)
        {
            return false;
        }

        if (counter == 4.6897 && SEML1 > UBC1 && cHigh < SEML1)
        {
            counter = 0;
            return true;
        }

        return false;
    }
inline bool StartRule_4_6948(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cLow > UBC1;
    }
inline bool StartRule_4_7191(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC3 = frame.current.StudySEM__C3;
        return cLow > SEMC3 && cLow > SEMC2 && cClose > SEMC1;
    }
inline bool StartRule_4_7196(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cLow > MAL3 && cLow > UBC1;
    }
inline bool StartRule_4_7247(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= maximum(SEMC1, UBC1);
    }
inline bool StartRule_4_7446_Positive(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double MAC3 = frame.current.StudyMA__C3;
        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML2 = frame.current.StudySEM__L2;
        if (SEML2 < MAC3 && SEML2 < MAL2 && MAL3 < MAL2)
        {
            return true;
        }
        else if (SEML2 > MAC3 && cHigh < SEML2)
        {
            return false;
        }

        return false;
    }
inline bool StartRule_4_7446_Negative(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double MAC3 = frame.current.StudyMA__C3;
        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML2 = frame.current.StudySEM__L2;
        if (SEML2 < MAC3 && SEML2 < MAL2 && MAL3 < MAL2)
        {
            return false;
        }
        else if (SEML2 > MAC3 && cHigh < SEML2)
        {
            return true;
        }

        return false;
    }
inline bool StartRule_4_7447(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        double LBC4 = frame.current.StudyBB__C4_1_LB;
        return cHigh >= minimum(UBC1, LBC4);
    }
inline bool StartRule_4_7749(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double LBC3 = frame.current.StudyBB__C3_1_LB;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= minimum(UBC1, LBC3);
    }
inline bool StartRule_4_7849(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double LBC3 = frame.current.StudyBB__C3_1_LB;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= minimum(UBC1, LBC3);
    }
inline bool StartRule_4_8296(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double LB2C4 = frame.current.StudyBB__C4_2_LB;
        double LB2C5 = frame.current.StudyBB__C5_2_LB;
        double LBC2 = frame.current.StudyBB__C2_1_LB;
        return cLow > LB2C5 && cLow > LB2C4 && cLow > LBC2;
    }
inline bool StartRule_4_8698(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double LB2C4 = frame.current.StudyBB__C4_2_LB;
        double LB2C3 = frame.current.StudyBB__C3_2_LB;
        return cLow > LB2C3 && cLow > LB2C4;
    }
inline bool StartRule_4_8699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_4_8897(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL3;
    }
inline bool StartRule_4_8898(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL3;
    }
inline bool StartRule_4_8899(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL3;
    }
inline bool StartRule_4_9449(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double MAC1 = frame.current.StudyMA__C1;
        double MAC2 = frame.current.StudyMA__C2;
        return cClose > MAC1 && cClose > MAC2;
    }
inline bool StartRule_4_9835(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh > UBC1;
    }
inline bool StartRule_4_9893(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC3 = frame.current.StudySEM__C3;
        return ((cLow > SEMC3) || (MAL3 > MAL1));
    }
inline bool StartRule_4_9895(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return ((SEMC1 < UBC1 && cLow > MAL3) || (SEMC1 > UBC1 && cLow > MAL3 && cLow > SEMC1));
    }
inline bool StartRule_6_4448(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC2 = frame.current.StudySEM__C2;
        return cHigh >= SEMC2;
    }
inline bool StartRule_6_4548(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UB2C1 = frame.current.StudyBB__C1_2_UB;
        return cHigh >= UB2C1;
    }
inline bool StartRule_6_4549(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        return cHigh >= SEMC1;
    }
inline bool StartRule_6_4747(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_6_5149(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UB2C1 = frame.current.StudyBB__C1_2_UB;
        return cHigh >= UB2C1;
    }
inline bool StartRule_6_6447(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double MAL2 = frame.current.StudyMA__L2;
        double SEML2 = frame.current.StudySEM__L2;
        return cHigh < SEML2 && SEML2 > MAL2;
    }
inline bool StartRule_6_6448(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        return cHigh >= SEMC1;
    }
inline bool StartRule_6_6694(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL2 = frame.current.StudyMA__L2;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC3 = frame.current.StudySEM__C3;
        return MAL2 > SEMC2 && cLow > SEMC3;
    }
inline bool StartRule_6_6697(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAC3 = frame.current.StudyMA__C3;
        double MAC2 = frame.current.StudyMA__C2;
        return MAC2 > MAC3;
    }
inline bool StartRule_6_6699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_6_7396(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_6_7495(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
    }
inline bool StartRule_7_0596(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC8 = frame.current.StudySEM__C8;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return SEMC1 > SEMC8 && cLow > SEML1 && cLow > SEML2 && cLow > MAL3;
    }
inline bool StartRule_7_0697(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_1299(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL2 = frame.current.StudyMA__L2;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEML1 = frame.current.StudySEM__L1;
        if (SEML1 > MAL2 || SEML1 > MAL2)
        {
            if (cLow > SEMC2)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_7_1495(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2 && cLow > MAL3;
    }
inline bool StartRule_7_1549(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double UBC8 = frame.current.StudyBB__C8_1_UB;
        return cHigh >= minimum(SEMC5, UBC8);
    }
inline bool StartRule_7_1649(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double SEMC8 = frame.current.StudySEM__C8;
        return SEMC5 < SEMC8 && cHigh >= SEMC5;
    }
inline bool StartRule_7_1699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
    }
inline bool StartRule_7_1741(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_1947(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEML1 = frame.current.StudySEM__L1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return SEML1 > UBC1 && cHigh < SEML1;
    }
inline bool StartRule_7_1948(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_1998(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return (cLow > MAL1 || SEML2 > MAL2 || SEML1 > MAL2 || MAL3 > MAL2);
    }
inline bool StartRule_7_2244(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cClose = frame.current.Close;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cClose > UBC1;
    }
inline bool StartRule_7_2397(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
    }
inline bool StartRule_7_2398(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC2 = frame.current.StudySEM__C2;
        return cLow > SEMC2;
    }
inline bool StartRule_7_2699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_2948(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC3 = frame.current.StudySEM__C3;
        return cHigh >= SEMC3;
    }
inline bool StartRule_7_2999(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double MAL3 = frame.current.StudyMA__L3;
        return cLow > MAL1 && cLow > MAL3;
    }
inline bool StartRule_7_3435(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_3436(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_3437(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_3439(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_3496(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2 && cLow > MAL3;
    }
inline bool StartRule_7_3598(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAC1 = frame.current.StudyMA__C1;
        return cLow > MAC1;
    }
inline bool StartRule_7_3599(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double SEMC2 = frame.current.StudySEM__C2;
        return (cLow > SEMC2 || cLow > MAL1);
    }
inline bool StartRule_7_3648(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double SEMC8 = frame.current.StudySEM__C8;
        return cHigh >= minimum(SEMC5, SEMC8);
    }
inline bool StartRule_7_4247(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC8 = frame.current.StudySEM__C8;
        return cHigh >= SEMC8;
    }
inline bool StartRule_7_4248(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC13 = frame.current.StudySEM__C13;
        return cHigh >= SEMC13;
    }
inline bool StartRule_7_4448(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_4545(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEMC1 = frame.current.StudySEM__C1;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        return SEMC1 > LBC1;
    }
inline bool StartRule_7_4547(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC5 = frame.current.StudySEM__C5;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        return cHigh >= SEMC5 && SEMC1 > LBC1;
    }
inline bool StartRule_7_4698(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        return cLow > MAL1;
    }
inline bool StartRule_7_4699(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        return cLow > MAL1;
    }
inline bool StartRule_7_4798(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2 && cLow > MAL1 && cLow > MAL3;
    }
inline bool StartRule_7_4997(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_5399(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML2 && cLow > SEML1;
    }
inline bool StartRule_7_5492(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        return cLow > SEMC1;
        
    }
inline bool StartRule_7_5491(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        

        return cLow > SEMC1 && SEMC1 < UBC1;    
        }
inline bool StartRule_7_5598(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_5599(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_6148(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_6199(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > MAL3 && cLow > SEMC1 && cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_6395(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        return cLow > MAL1;
    }
inline bool StartRule_7_6399(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC2 = frame.current.StudySEM__C2;
        double UB2C5 = frame.current.StudyBB__C5_2_UB;
        if (SEMC1 > UB2C5 && SEMC2 > UB2C5 && SEMC1 < SEMC2)
        {
            if (cLow > SEMC1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_7_6547(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh > UBC1;
    }
inline bool StartRule_7_6548(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double SEML2 = frame.current.StudySEM__L2;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh < SEML2 && SEML2 > UBC1;
    }
inline bool StartRule_7_6592(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC2 = frame.current.StudySEM__C2;
        if (SEMC1 < SEMC2)
        {
            if (cLow > SEMC1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_7_6593(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC2 = frame.current.StudySEM__C2;
        if (SEMC1 < SEMC2)
        {
            if (cLow > SEMC1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_7_6597(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC3 = frame.current.StudySEM__C3;
        double SEMC5 = frame.current.StudySEM__C5;
        return (SEMC2 > SEMC5 || SEMC3 > SEMC5);
    }
inline bool StartRule_7_6599(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEMC2 = frame.current.StudySEM__C2;
        double SEMC3 = frame.current.StudySEM__C3;
        double SEMC5 = frame.current.StudySEM__C5;
        double LBC5 = frame.current.StudyBB__C5_1_LB;
        if (SEMC1 < LBC5 && SEMC2 < LBC5 && SEMC3 < LBC5 && SEMC5 < LBC5)
        {
            if (cLow > SEMC2 && cLow > SEMC1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }

        return false;
    }
inline bool StartRule_7_7499(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAL1 = frame.current.StudyMA__L1;
        double SEMC5 = frame.current.StudySEM__C5;
        double LB2C8 = frame.current.StudyBB__C8_2_LB;
        double LB2C13 = frame.current.StudyBB__C13_2_LB;
        if (MAL1 > LB2C8 || MAL1 > LB2C13)
        {
            if (cLow > SEMC5)
            {
                return true;
            }
        }

        return MAL1 < LB2C8 && MAL1 < LB2C13;
    }
inline bool StartRule_7_7692(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_7798(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return cLow > SEML1 && cLow > SEML2;
    }
inline bool StartRule_7_8992(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        return (SEML2 > SEML1 || SEML2 > LBC1);
    }
inline bool StartRule_7_8994(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        return SEML2 > SEML1;
    }
inline bool StartRule_7_8995(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML2 = frame.current.StudySEM__L2;
        if (MAL2 >= SEMC1)
        {
            return true;
        }
        else if (MAL2 < SEMC1)
        {
            if (SEML2 > MAL2 || MAL3 > MAL2)
            {
                return true;
            }
            else
            {
                return false;
            }
        }

        return false;
    }
inline bool StartRule_7_8996(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        return (SEML2 > SEML1 || SEML2 > LBC1);
    }
inline bool StartRule_7_8998(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAC1 = frame.current.StudyMA__C1;
        double MAL1 = frame.current.StudyMA__L1;
        double SEMC3 = frame.current.StudySEM__C3;
        return (cLow > MAC1 || cLow > MAL1 || cLow > SEMC3);
    }
inline bool StartRule_7_8999(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double MAC1 = frame.current.StudyMA__C1;
        double MAL1 = frame.current.StudyMA__L1;
        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC5 = frame.current.StudyBB__C5_1_UB;
        if ((MAL3 < UBC5 || MAL3 < MAL2))
        {
            if (MAL2 >= SEMC1)
            {
                return true;
            }
            else if (MAL2 < SEMC1)
            {
                if (cLow > MAL1 || cLow > MAC1)
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }
        }

        return false;
    }
inline bool StartRule_7_9197(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAL2 = frame.current.StudyMA__L2;
        double MAL3 = frame.current.StudyMA__L3;
        double SEML2 = frame.current.StudySEM__L2;
        return (MAL3 < MAL2 || SEML2 < MAL2);
    }
inline bool StartRule_7_9349(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double MAC2 = frame.current.StudyMA__C2;
        return cHigh >= MAC2;
    }
inline bool StartRule_7_9599(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double MAL3 = frame.current.StudyMA__L3;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        auto C1_SEMShortTrend = frame.current.StudyCycleTrendEx__C1_SEMShortTrend;
        return (MAL3 < LBC1 || C1_SEMShortTrend != 0);
    }
inline bool StartRule_7_9942(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        return cHigh >= UBC1;
    }
inline bool StartRule_7_9945(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cHigh = frame.current.High;
        double UB2C1 = frame.current.StudyBB__C1_2_UB;
        double UB2C2 = frame.current.StudyBB__C2_2_UB;
        double UBC5 = frame.current.StudyBB__C5_1_UB;
        return (cHigh >= UB2C1 || cHigh >= UB2C2 || cHigh >= UBC5);
    }
inline bool StartRule_7_9996(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;

        double cLow = frame.current.Low;
        double LBC2 = frame.current.StudyBB__C2_1_LB;
        return cLow > LBC2;
    }
inline bool StopRule_Negative_7_7449(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double SEMC5 = frame.current.StudySEM__C5;
        {
            if (cLow >= SEMC5)
            {
                counter = 7.7449;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_Negative_4_3449(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double SEMC3 = frame.current.StudySEM__C3;
        double SEMC21 = frame.current.StudySEM__C21;
        {
            if (SEMC3 > SEMC21 && cLow > SEMC21 && cLow > SEMC3)
            {
                counter = 4.3449;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_Negative_4_3349(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double MAC3 = frame.current.StudyMA__C3;
        {
            if (cLow > MAC3)
            {
                counter = 4.3349;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_1_9894(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEML2 = frame.current.StudySEM__L2;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        if (SEML2 > UBC1 && cHigh < SEML2)
        {
            counter = 1.9894;
            return true;
        }
    
        return false;
    }
inline bool StopRule_4_0199(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double MAC5 = frame.current.StudyMA__C5;
        double SEMC5 = frame.current.StudySEM__C5;
        {
            if (cLow >= maximum(MAC5, SEMC5))
            {
                counter = 4.0199;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_0299(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double UBC5 = frame.current.StudyBB__C5_1_UB;
        {
            if (cHigh >= UBC5)
            {
                counter = 4.0299;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_2799(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAL3 = frame.current.StudyMA__L3;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < MAL3 && MAL3 > UBC1)
            {
                counter = 4.2799;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_3292(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        {
            if (cHigh < SEML1 && cHigh < SEML2)
            {
                counter = 4.3292;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_6895(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        double LBC1 = frame.current.StudyBB__C1_1_LB;
        {
            if (cHigh < SEMC1 && SEMC1 > LBC1)
            {
                counter = 4.6895;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_6897(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double MAC1 = frame.current.StudyMA__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        double cClose = frame.current.Close;
        {
            if (cClose < SEML2 && SEML2 < MAC1)
            {
                counter = 4.6897;
                return true;
            }
    
            if (cClose < SEML1 && SEML2 > MAC1)
            {
                counter = 4.6897;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_7446(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double MAC3 = frame.current.StudyMA__C3;
        double SEML2 = frame.current.StudySEM__L2;
        double cClose = frame.current.Close;
        {
            if (cClose < SEML2 && SEML2 > MAC3)
            {
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_7799(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAC2 = frame.current.StudyMA__C2;
        {
            if (cHigh >= MAC2)
            {
                counter = 4.7799;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8296(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAC5 = frame.current.StudyMA__C5;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < MAL3 && MAL3 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh < SEMC1 && SEMC1 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh >= MAC5)
            {
                counter = 4.8298;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8297(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double LBC5 = frame.current.StudyBB__C5_1_LB;
        double MAC5 = frame.current.StudyMA__C5;
        double SEMC5 = frame.current.StudySEM__C5;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh >= UBC1 && UBC1 > LBC5)
            {
                counter = 4.8297;
                return true;
            }
    
            if (cHigh >= SEMC5 && UBC1 < LBC5)
            {
                counter = 4.8297;
                return true;
            }
    
            if (cHigh >= MAC5)
            {
                counter = 4.8297;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8298(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAC5 = frame.current.StudyMA__C5;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < MAL3 && MAL3 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh < SEMC1 && SEMC1 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh >= MAC5)
            {
                counter = 4.8298;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8299(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAC5 = frame.current.StudyMA__C5;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < MAL3 && MAL3 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh < SEMC1 && SEMC1 > UBC1)
            {
                counter = 4.8298;
                return true;
            }
    
            if (cHigh >= MAC5)
            {
                counter = 4.8298;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8396(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAC5 = frame.current.StudyMA__C5;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < MAL3 && MAL3 > UBC1)
            {
                counter = 4.8396;
                return true;
            }
    
            if (cHigh < SEMC1 && SEMC1 > UBC1)
            {
                counter = 4.8396;
                return true;
            }
    
            if (cHigh >= MAC5)
            {
                counter = 4.8396;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8397(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double LBC5 = frame.current.StudyBB__C5_1_LB;
        double MAC2 = frame.current.StudyMA__C2;
        {
            if (cLow > MAC2 && cLow > LBC5)
            {
                counter = 4.8399;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8398(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double LBC5 = frame.current.StudyBB__C5_1_LB;
        double MAC2 = frame.current.StudyMA__C2;
        {
            if (cLow > MAC2 && cLow > LBC5)
            {
                counter = 4.8399;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8399(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cLow = frame.current.Low;
        double LBC5 = frame.current.StudyBB__C5_1_LB;
        double MAC2 = frame.current.StudyMA__C2;
        {
            if (cLow > MAC2 && cLow > LBC5)
            {
                counter = 4.8399;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_8898(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        if (SEMC1 > UBC1 && cHigh < SEMC1)
        {
            counter = 4.8898;
            return true;
        }
    
        return false;
    }
inline bool StopRule_6_5198(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEML1 = frame.current.StudySEM__L1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < SEML1 && SEML1 > UBC1)
            {
                counter = 6.5198;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_6_7696(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double SEMC1 = frame.current.StudySEM__C1;
        {
            if (cHigh < SEMC1 && SEMC1 > SEMC5)
            {
                counter = 6.7697;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_6_7697(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double SEMC1 = frame.current.StudySEM__C1;
        {
            if (cHigh < SEMC1 && SEMC1 > SEMC5)
            {
                counter = 6.7697;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_7_1599(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < SEMC1 && SEMC1 > UBC1)
            {
                counter = 7.1599;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_4_9642(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cClose = frame.current.Close;
        double MAL2 = frame.current.StudyMA__L2;
		if (cClose < MAL2)
		{
			counter = 4.9642;
			return true;
		}
    
        return false;
    }
inline bool StopRule_7_1795(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double MAL3 = frame.current.StudyMA__L3;
        double SEMC1 = frame.current.StudySEM__C1;
        double SEML1 = frame.current.StudySEM__L1;
        double SEML2 = frame.current.StudySEM__L2;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < SEMC1 && SEMC1 > UBC1 && SEML1 > UBC1 && SEMC1 > UBC1 && MAL3 > UBC1 && (SEML1 > SEMC1 || SEML2 > SEMC1))
            {
                counter = 7.1795;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_7_2999(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEMC5 = frame.current.StudySEM__C5;
        double SEMC8 = frame.current.StudySEM__C8;
        {
            if (cHigh >= minimum(SEMC5, SEMC8))
            {
                counter = 7.2999;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_7_3598(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double SEML1 = frame.current.StudySEM__L1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        {
            if (cHigh < SEML1 && SEML1 > UBC1)
            {
                counter = 7.3598;
                return true;
            }
        }
    
        return false;
    }
inline bool StopRule_7_9992(const RuleFrame& frame, [[maybe_unused]] double& counter) {
        if (!frame.has_previous) return false;
    
        double cHigh = frame.current.High;
        double C5_SEMTrend = frame.current.StudyCycleTrendEx__C5_SEMTrend;
        double SEMC1 = frame.current.StudySEM__C1;
        double UBC1 = frame.current.StudyBB__C1_1_UB;
        if (C5_SEMTrend == -0.1 && SEMC1 > UBC1 && cHigh < SEMC1)
        {
            counter = 7.9992;
            return true;
        }
    
        return false;
    }
inline std::vector<double> basic_triggers(const Context& context,bool getAll) {

        const auto& MAC1 = context.MAC1;
        const auto& MAC13 = context.MAC13;
        const auto& MAC2 = context.MAC2;
        const auto& MAC21 = context.MAC21;
        const auto& MAC34 = context.MAC34;
        const auto& MAC3 = context.MAC3;
        const auto& MAC4 = context.MAC4;
        const auto& MAC5 = context.MAC5;
        const auto& MAC8 = context.MAC8;
        const auto& MAC55 = context.MAC55;
        const auto& MAC89 = context.MAC89;
        const auto& MAL1 = context.MAL1;
        const auto& MAL2 = context.MAL2;
        const auto& MAL3 = context.MAL3;
        const auto& SEMC1 = context.SEMC1;
        const auto& SEMC13 = context.SEMC13;
        const auto& SEMC34 = context.SEMC34;
        const auto& SEMC2 = context.SEMC2;
        const auto& SEMC21 = context.SEMC21;
        const auto& SEMC3 = context.SEMC3;
        const auto& SEMC4 = context.SEMC4;
        const auto& SEMC5 = context.SEMC5;
        const auto& SEMC8 = context.SEMC8;
        const auto& SEMC55 = context.SEMC55;
        const auto& SEMC89 = context.SEMC89;
        const auto& LB2C13 = context.LB2C13;
        const auto& LB2C21 = context.LB2C21;
        const auto& LB2C34 = context.LB2C34;
        const auto& LB2C3 = context.LB2C3;
        const auto& LB2C4 = context.LB2C4;
        const auto& LB2C5 = context.LB2C5;
        const auto& LB2C8 = context.LB2C8;
        const auto& LB2C89 = context.LB2C89;
        const auto& UBC1 = context.UBC1;
        const auto& LBC1 = context.LBC1;
        const auto& LBC13 = context.LBC13;
        const auto& LBC34 = context.LBC34;
        const auto& LBC89 = context.LBC89;
        const auto& LBC2 = context.LBC2;
        const auto& LBC21 = context.LBC21;
        const auto& LBC3 = context.LBC3;
        const auto& LBC4 = context.LBC4;
        const auto& LBC5 = context.LBC5;
        const auto& LBC8 = context.LBC8;
        const auto& UB2C1 = context.UB2C1;
        const auto& UB2C5 = context.UB2C5;
        const auto& UB2C4 = context.UB2C4;
        const auto& UBC13 = context.UBC13;
        const auto& UBC2 = context.UBC2;
        const auto& UBC3 = context.UBC3;
        const auto& UBC4 = context.UBC4;
        const auto& UBC5 = context.UBC5;
        const auto& UBC8 = context.UBC8;
        const auto& UBC21 = context.UBC21;
        const auto& UB2C13 = context.UB2C13;
        const auto& UB2C21 = context.UB2C21;
        const auto& UB2C8 = context.UB2C8;
        const auto& C13_SEMTrend = context.C13_SEMTrend;
        const auto& C3_SEMTrend = context.C3_SEMTrend;
        const auto& C3_C13_S_Cont_LB1 = context.C3_C13_S_Cont_LB1;
        const auto& C1_C5_S_Cont_LB1 = context.C1_C5_S_Cont_LB1;
        const auto& C1_C5_S_Cont_LB2 = context.C1_C5_S_Cont_LB2;
        const auto& C2_MAC_Pivot_Trend = context.C2_MAC_Pivot_Trend;
        const auto& C2_SEMShortTrend = context.C2_SEMShortTrend;
        const auto& C3_C13_Flag_Trend_Lower = context.C3_C13_Flag_Trend_Lower;
        const auto& C3_C5_S_Cont_LB1 = context.C3_C5_S_Cont_LB1;
        const auto& C3_C8_L_Cont_UB1 = context.C3_C8_L_Cont_UB1;
        const auto& C3_C8_S_Cont_LB1 = context.C3_C8_S_Cont_LB1;
        const auto& C2_C8_L_Cont_UB1 = context.C2_C8_L_Cont_UB1;
        const auto& C3_MAC_Pivot_Trend = context.C3_MAC_Pivot_Trend;
        const auto& C3_SEMShortTrend = context.C3_SEMShortTrend;
        const auto& C21_SEMTrend = context.C21_SEMTrend;
        const auto& C5_C21_Flag_Trend_Lower = context.C5_C21_Flag_Trend_Lower;
        const auto& C5_C2_MATrend = context.C5_C2_MATrend;
        const auto& C5_C3_MATrend = context.C5_C3_MATrend;
        const auto& C5_MAC_Pivot_Trend = context.C5_MAC_Pivot_Trend;
        const auto& C5_Pivot_Status = context.C5_Pivot_Status;
        const auto& C5_Pivot_Status_Odd = context.C5_Pivot_Status_Odd;
        const auto& C21_Pivot_Status = context.C21_Pivot_Status;
        const auto& C5_SEMTrend = context.C5_SEMTrend;
        const auto& C4_SEMTrend = context.C4_SEMTrend;
        const auto& L1_C2_S_Cont_LB1 = context.L1_C2_S_Cont_LB1;
        const auto& L1_C2_S_Cont_LB2 = context.L1_C2_S_Cont_LB2;
        const auto& L1_C3_S_Cont_LB1 = context.L1_C3_S_Cont_LB1;
        const auto& L1_C3_S_Cont_LB2 = context.L1_C3_S_Cont_LB2;
        const auto& L2_MAC_Pivot_Trend = context.L2_MAC_Pivot_Trend;
        const auto& C2_MAC_SupRes = context.C2_MAC_SupRes;
        const auto& C3_MAC_SupRes = context.C3_MAC_SupRes;
        const auto& C5_MAC_SupRes = context.C5_MAC_SupRes;
        const auto& L2_MAC_SupRes = context.L2_MAC_SupRes;
        const auto& C8_SEMTrend = context.C8_SEMTrend;
        const auto& C21_UBLB1_Dir = context.C21_UBLB1_Dir;
        const auto& C21_UBLB2_Dir = context.C21_UBLB2_Dir;
        const auto& C13_UBLB1_Dir = context.C13_UBLB1_Dir;
        const auto& C2_C5_LLB2_Cont_MAC = context.C2_C5_LLB2_Cont_MAC;
        const auto& pC2_C5_LLB2_Cont_MAC = context.pC2_C5_LLB2_Cont_MAC;
        const auto& LB2C2 = context.LB2C2;
        const auto& C3_C5_LLB2_Cont_MAC = context.C3_C5_LLB2_Cont_MAC;
        const auto& LB2C1 = context.LB2C1;
        const auto& C2_C8_S_Cont_MAC = context.C2_C8_S_Cont_MAC;
        const auto& C13_UBLB2_Dir = context.C13_UBLB2_Dir;
        const auto& cParam = context.cParam;

        std::vector<double> matches;


        if (SEMC5 < LB2C13 && SEMC5 < LB2C21 && UBC1 < LBC4) { 
            if (!getAll)
                return {4.71};
            matches.push_back(4.71);
        }


        if (SEMC1 < MAC1 && SEMC1 < LB2C5 && (MAL2 < SEMC3 || MAL2 < SEMC4) && MAL2 < MAC1 
            && SEMC3 < MAC3 && SEMC5 < MAC5 && MAC1 > SEMC2 && MAC1 > SEMC3 && MAC1 > SEMC4 && MAC1 > SEMC5
            && MAL2 > SEMC2) {

            if (!getAll)
                return {4.99};
            matches.push_back(4.99);
        }

        if (SEMC21 < LBC13 && SEMC13 < LBC8 && SEMC8 < LBC5 && SEMC5 < LBC5 && SEMC5 > SEMC8)
        {
            if (!getAll)
                return {6.36};
            matches.push_back(6.36);
        }

        if (SEMC5 > UBC21 && MAC5 > UBC21 && SEMC21 > UBC21 && SEMC5 < MAC5 && SEMC8 > MAC8 && SEMC13 > MAC13 && !(MAC8 > UBC21 && SEMC21 > UBC21 && SEMC8 < MAC8 && SEMC13 > MAC13))
        {
            if (SEMC8 > UBC8 && SEMC1 < UBC8 && SEMC2 < UBC8 && SEMC3 < UBC8 && SEMC4 < UBC8 && SEMC5 < UBC8 && SEMC13 < UBC8 && SEMC21 < UBC8)
            {
                if (!getAll)
                    return {4.01};
                matches.push_back(4.01);
            }
            else
            {
                if (!getAll)
                    return {6.66};
                matches.push_back(6.66);
            }
        }

        if (SEMC5 > MAC5 && SEMC5 < UBC5 && SEMC1 > MAC1 && UBC1 < MAC5 && ((SEMC5 > SEMC8) || (MAL2 > SEMC8)))
        {
            if (!getAll)
                return {7.16};
            matches.push_back(7.16);
        }

        if (MAC3 > UBC8 && MAL2 < LBC3)
        {
            if (!getAll)
                return {7.29};
            matches.push_back(7.29);
        }

        if (SEMC2 > UB2C5 && SEMC1 > UB2C5 && SEMC1 < SEMC2 && SEMC4 > UBC4 && SEMC5 > UBC5 && SEMC8 > UBC8)
        {
            if (!getAll)
                return {7.26};
            matches.push_back(7.26);
        }

        if (SEMC8 < LBC5 && SEMC13 < LBC8 && SEMC21 < LBC13 && SEMC34 < LBC21 && SEMC8 < SEMC13 && SEMC13 < SEMC21 && SEMC21 < SEMC34 && SEMC5 < LB2C13 && SEMC5 < LB2C21 && MAL1 < LB2C13 && MAL1 < LB2C21 && MAL2 < LB2C13 && MAL2 < LB2C21)
        {
            if (!getAll)
                return {7.24};
            matches.push_back(7.24);
        }

        if (SEMC21 < LBC21 && SEMC13 > LBC13 && SEMC13 < MAC13 && SEMC13 < SEMC21)
        {
            if (!getAll)
                return {7.48};
            matches.push_back(7.48);
        }

        if (SEMC21 < MAC21 && SEMC21 > LBC21 && cParam.C21_SEMLB1LB2_Stage == -1)
        {
            if (!getAll)
                return {7.45};
            matches.push_back(7.45);
        }

        if (SEMC21 < MAC21 && SEMC21 > LBC21 && SEMC13 < LBC13 && SEMC5 < LBC5 && SEMC13 < LBC8 && SEMC8 < LBC5 && MAL2 < SEMC8 && MAL2 < SEMC13 && MAL2 > LB2C5)
        {
            if (!getAll)
                return {7.42};
            matches.push_back(7.42);
        }

        if (SEMC21 < MAC21 && SEMC21 > LBC21 && SEMC13 < LBC13 && SEMC5 < MAC5 && SEMC5 < SEMC21 && SEMC21 < MAC5)
        {
            if (!getAll)
                return {7.43};
            matches.push_back(7.43);
        }

        if (SEMC21 < MAC21 && SEMC21 > LBC21 && SEMC13 < LBC13 && MAC21 > MAC89 && MAL2 > LB2C21)
        {
            if (!getAll)
                return {7.47};
            matches.push_back(7.47);
        }

        if ((C2_C8_L_Cont_UB1 == 1 && C3_C8_L_Cont_UB1 == 1) && SEMC3 > SEMC5 && (MAL2 > MAC1 || SEMC1 > MAC1))
        {
            if (!getAll)
                return {4.92};
            matches.push_back(4.92);
        }

        if (SEMC21 > MAC21 && SEMC21 < UBC21 && SEMC13 < LBC13 && MAC21 < MAC89)
        {
            if (!getAll)
                return {7.52};
            matches.push_back(7.52);
        }

        if (SEMC21 > MAC21 && SEMC21 < UBC21 && SEMC13 < LBC13 && MAC21 > MAC89 && MAC13 > MAC89 && SEMC8 < LBC8 && MAC1 > LB2C21 && SEMC8 < LB2C13 && SEMC5 < LB2C13)
        {
            if (!getAll)
                return {7.51};
            matches.push_back(7.51);
        }

        if (SEMC21 > MAC21 && SEMC21 < UBC21 && SEMC13 < LBC13 && MAC21 > MAC89 && MAC13 > MAC89 && SEMC8 < LBC8 && MAC1 > LB2C21 && SEMC5 > SEMC8)
        {
            if (!getAll)
                return {7.49};
            matches.push_back(7.49);
        }

        if (MAC2 < LBC13 && SEMC8 < MAC8 && SEMC8 > LBC8 && SEMC13 < MAC13 && SEMC5 < LBC5 && SEMC21 < UBC21 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {7.55};
            matches.push_back(7.55);
        }

        if (MAC2 < LBC13 && SEMC8 < MAC8 && SEMC8 > LBC8 && SEMC13 < MAC13 && SEMC5 < LBC5 && SEMC21 < MAC21 && C21_UBLB2_Dir == 1 && C21_UBLB1_Dir == 1) { 

            if (!getAll)
                return {7.54};
            matches.push_back(7.54);
        }

        if (SEMC3 > UB2C5 && SEMC2 > UB2C5 && SEMC1 > UB2C5 && SEMC5 > UBC5)
        {
            if (!getAll)
                return {7.69};
            matches.push_back(7.69);
        }

        if (SEMC13 < MAC13 && SEMC5 < UBC5 && SEMC8 < UBC8 && (MAL2 > UB2C13 || MAL1 > UB2C13 || MAL3 > UB2C13))
        {
            if (!getAll)
                return {7.59};
            matches.push_back(7.59);
        }

        if (MAL2 < MAC21 && SEMC13 < MAC13 && SEMC21 > UBC21 && C13_UBLB1_Dir == 1 && C13_UBLB2_Dir == -1)
        {
            if (!getAll)
                return {7.62};
            matches.push_back(7.62);
        }

        if (SEMC13 < LBC13 && SEMC21 > UBC21)
        {
            if (!getAll)
                return {7.58};
            matches.push_back(7.58);
        }

        if (MAL2 < MAC21 && SEMC13 < MAC13 && C13_UBLB1_Dir == 1 && C13_UBLB2_Dir == -1)
        {
            if (!getAll)
                return {7.61};
            matches.push_back(7.61);
        }

        if (SEMC21 > UBC21 && MAL2 < LB2C8 && MAL2 < LB2C13 && MAC1 > LB2C13 && MAC1 > LB2C8)
        {
            if (!getAll)
                return {7.74};
            matches.push_back(7.74);
        }

        if (SEMC5 < MAC5 && LB2C5 > MAC8 && MAL2 < SEMC5 && MAC5 > MAC8)
        {
            if (!getAll)
                return {4.02};
            matches.push_back(4.02);
        }

        if (SEMC8 > UBC8 && SEMC5 < LBC5)
        {
            if (!getAll)
                return {4.14};
            matches.push_back(4.14);
        }

        if (SEMC8 > UBC8 && SEMC1 < UBC8 && SEMC2 < UBC8 && SEMC3 < UBC8 && SEMC4 < UBC8 && SEMC5 < UBC8 && SEMC13 < UBC8 && SEMC21 < UBC8)
        {
            if (!getAll)
                return {4.01};
            matches.push_back(4.01);
        }

        if (SEMC5 > MAC5 && SEMC5 < UBC5 && SEMC1 > MAC1 && UBC1 < MAC5)
        {
            if (!getAll)
                return {7.15};
            matches.push_back(7.15);
        }

        if (SEMC5 > UBC5 && SEMC3 < LBC3)
        {
            if (!getAll)
                return {4.05};
            matches.push_back(4.05);
        }

        if (SEMC5 > UBC5 && SEMC1 < UBC5 && SEMC2 < UBC5 && SEMC3 < UBC5 && SEMC4 < UBC5 && SEMC13 < UBC5 && SEMC21 < UBC5 && SEMC8 < UBC5)
        {
            if (!getAll)
                return {7.36};
            matches.push_back(7.36);
        }

        if (SEMC5 > UBC5 && SEMC1 < UBC5 && SEMC2 < UBC5 && SEMC3 < UBC5 && SEMC4 < UBC5 && SEMC13 < UBC5 && SEMC21 < UBC5 && SEMC8 > UBC5)
        {
            if (!getAll)
                return {7.35};
            matches.push_back(7.35);
        }

        if (SEMC13 > UBC13 && SEMC8 < LBC8)
        {
            if (!getAll)
                return {4.08};
            matches.push_back(4.08);
        }

        if (SEMC13 > UBC13 && SEMC8 > UBC8 && SEMC21 < UBC21 && SEMC8 < SEMC13 && SEMC5 < MAC5)
        {
            if (!getAll)
                return {4.07};
            matches.push_back(4.07);
        }

        if (SEMC21 < UBC21 && SEMC21 < UB2C5 && SEMC21 > UBC5 && MAL2 < SEMC21 && SEMC13 < SEMC21 && SEMC8 < SEMC21 && SEMC5 < SEMC21 && SEMC5 < UBC5 && SEMC5 > MAC5 && SEMC13 < MAC13 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {4.34};
            matches.push_back(4.34);
        }

        if (SEMC8 < LBC8 && SEMC5 < LBC5 && SEMC3 < LBC3 && SEMC2 < LBC2 && SEMC1 < LBC1 && SEMC21 > MAC21 && SEMC13 > LBC13 && SEMC8 < LBC5 && SEMC8 < MAC2 && SEMC5 < LBC3 && MAL2 > MAC89)
        {
            if (!getAll)
                return {4.36};
            matches.push_back(4.36);
        }

        if (MAC5 > MAC89 && MAC13 > MAC21 && SEMC21 > MAC21 && MAC3 < LBC13 && SEMC13 < LBC13 && SEMC13 < MAC3)
        {
            if (!getAll)
                return {4.48};
            matches.push_back(4.48);
        }

        if (MAC2 > MAC3 && MAC3 > MAC5 && MAC5 < MAC13 && SEMC5 > MAC5 && SEMC8 < MAC8 && SEMC13 < LBC13 && SEMC5 > SEMC13 && SEMC8 > SEMC13 && SEMC2 < LBC2 && SEMC1 < MAC1 && MAL2 > SEMC2)
        {
            if (!getAll)
                return {4.43};
            matches.push_back(4.43);
        }

        if (SEMC1 < LB2C2 && SEMC2 < LB2C3)
        {
            if (!getAll)
                return {4.47};
            matches.push_back(4.47);
        }

        if (SEMC5 < LBC5 && UBC1 < SEMC5 && UBC1 < SEMC3)
        {
            if (!getAll)
                return {4.52};
            matches.push_back(4.52);
        }

        if (SEMC5 < LB2C13 && SEMC5 < LB2C21 && MAC2 > MAC3)
        {
            if (!getAll)
                return {4.75};
            matches.push_back(4.75);
        }

        if (MAC2 < LB2C13 && MAC2 < LBC5)
        {
            if (!getAll)
                return {4.67};
            matches.push_back(4.67);
        }

        if (SEMC5 < LB2C13 && SEMC5 < LB2C21 && (MAC1 > MAC3 || MAC1 > MAC2))
        {
            if (!getAll)
                return {4.74};
            matches.push_back(4.74);
        }

        if (MAC2 < LB2C21 && MAC3 < LB2C21)
        {
            if (!getAll)
                return {4.73};
            matches.push_back(4.73);
        }

        if (MAL1 < LB2C5 && MAL2 < LB2C4 && MAL3 < LB2C2)
        {
            if (!getAll)
                return {4.87};
            matches.push_back(4.87);
        }

        if (SEMC5 > MAC5 && SEMC5 < UBC5 && SEMC8 > MAC8 && SEMC8 < UBC8 && SEMC5 < SEMC8 && C8_SEMTrend != -0.1 && C5_SEMTrend != -0.1)
        {
            if (!getAll)
                return {7.13};
            matches.push_back(7.13);
        }

        if (MAL1 > LB2C5 && MAL2 > LB2C4 && MAL3 < LB2C2)
        {
            if (!getAll)
                return {4.85};
            matches.push_back(4.85);
        }

        if (SEMC5 < MAC5 && SEMC8 < UBC8 && SEMC8 > MAC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && SEMC21 < MAC21 && SEMC21 > LBC21)
        {
            if (!getAll)
                return {7.19};
            matches.push_back(7.19);
        }

        if (MAL2 < LB2C13 && MAC8 > MAC13)
        {
            if (!getAll)
                return {7.93};
            matches.push_back(7.93);
        }

        if (SEMC2 < LB2C4 && SEMC1 > MAC1)
        {
            if (!getAll)
                return {4.88};
            matches.push_back(4.88);
        }

        if (MAL2 < LB2C3)
        {
            if (!getAll)
                return {4.86};
            matches.push_back(4.86);
        }

        if (SEMC1 < LB2C2 && SEMC2 < LB2C4 && SEMC3 > LB2C5)
        {
            if (!getAll)
                return {4.82};
            matches.push_back(4.82);
        }

        if (SEMC4 < LBC2 && SEMC2 < LB2C5 && SEMC3 > LB2C5)
        {
            if (!getAll)
                return {4.83};
            matches.push_back(4.83);
        }

        if (MAC2 < MAC5 && MAC1 > SEMC4 && UBC1 < SEMC5 && SEMC2 < LB2C4 && MAL2 > LB2C8 && MAL2 > LB2C5)
        {
            if (!getAll)
                return {4.84};
            matches.push_back(4.84);
        }

        if (MAC1 > SEMC3 && MAC1 > SEMC2 && MAC2 > LBC13 && SEMC5 > LB2C8 && (pC2_C5_LLB2_Cont_MAC == 1 || C2_C5_LLB2_Cont_MAC == 1))
        {
            if (!getAll)
                return {4.94};
            matches.push_back(4.94);
        }

        if (MAC2 > LBC13 && (C3_C5_LLB2_Cont_MAC == 1))
        {
            if (!getAll)
                return {4.91};
            matches.push_back(4.91);
        }

        if (SEMC3 <= minimum(LB2C13, LB2C21) && MAL2 > LB2C5 && MAC1 > SEMC4 && MAC1 > SEMC5 && SEMC2 < LB2C5)
        {
            if (!getAll)
                return {4.93};
            matches.push_back(4.93);
        }

    
		if (SEMC3 < LB2C5 && (MAC5 > MAC21 || MAC8 > MAC21) )
        {
            if (!getAll)
                return {4.97};
            matches.push_back(4.97);
        }

        if (SEMC3 < LB2C5 && MAC5 < MAC21 && MAC8 < MAC21) { 
        
			if (!getAll)
                return {4.98};
            matches.push_back(4.98);
        }

        if (LB2C1 > UBC3)
        {
            if (!getAll)
                return {7.84};
            matches.push_back(7.84);
        }

        if (MAL2 > UB2C13 && MAL2 > UB2C21 && MAC1 > UB2C8)
        {
            if (!getAll)
                return {6.37};
            matches.push_back(6.37);
        }

        if (SEMC13 > UBC13 && SEMC8 > UBC8 && SEMC21 < UBC21 && SEMC8 < SEMC13 && SEMC5 < UBC5 && SEMC5 > MAC5)
        {
            if (!getAll)
                return {4.06};
            matches.push_back(4.06);
        }

        if (L2_MAC_Pivot_Trend == -1 && C2_MAC_Pivot_Trend == -1 && C3_MAC_Pivot_Trend == -1 && C5_MAC_Pivot_Trend == 1 && C5_C3_MATrend == -1 && C5_C2_MATrend == -1 && L2_MAC_SupRes > C5_MAC_SupRes && C2_MAC_SupRes > C5_MAC_SupRes && (L2_MAC_SupRes > C2_MAC_SupRes || L2_MAC_SupRes > C3_MAC_SupRes))
        {
            if (!getAll)
                return {6.9};
            matches.push_back(6.9);
        }

        if (SEMC2 > UB2C5 && SEMC3 > UB2C5 && SEMC2 > UB2C1 && SEMC3 > UB2C1)
        {
            if (!getAll)
                return {6.73};
            matches.push_back(6.73);
        }

        if (SEMC1 > SEMC5 && SEMC1 < MAC1 && SEMC5 > UBC5)
        {
            if (!getAll)
                return {6.77};
            matches.push_back(6.77);
        }

        if (SEMC5 < SEMC8 && SEMC5 < SEMC13 && SEMC5 < SEMC21 && SEMC5 > UBC5 && SEMC8 > UBC8 && SEMC13 > UBC13 && SEMC21 > UBC21)
        {
            if (!getAll)
                return {6.76};
            matches.push_back(6.76);
        }

        if (MAC1 > UB2C8)
        {
            if (!getAll)
                return {6.75};
            matches.push_back(6.75);
        }

        if (C5_Pivot_Status_Odd > 0)
        {
            if (!getAll)
                return {7.99};
            matches.push_back(7.99);
        }

        if ((C1_C5_S_Cont_LB2 == -1 && C1_C5_S_Cont_LB1 == -1))
        {
            if (!getAll)
                return {1.99};
            matches.push_back(1.99);
        }

        if (C1_C5_S_Cont_LB2 == -1)
        {
            if (!getAll)
                return {1.98};
            matches.push_back(1.98);
        }

        if (L1_C2_S_Cont_LB2 == -1 && L1_C2_S_Cont_LB1 == -1)
        {
            if (!getAll)
                return {1.97};
            matches.push_back(1.97);
        }

        if (L1_C2_S_Cont_LB2 == -1 && L1_C3_S_Cont_LB2 == -1)
        {
            if (!getAll)
                return {1.97};
            matches.push_back(1.97);
        }

        if (L1_C3_S_Cont_LB1 == -1)
        {
            if (!getAll)
                return {1.96};
            matches.push_back(1.96);
        }

        if ((C2_C8_S_Cont_MAC == -1))
        {
            if (!getAll)
                return {1.95};
            matches.push_back(1.95);
        }

        if (C3_C8_S_Cont_LB1 == -1 && C3_C5_S_Cont_LB1 == -1 && MAC1 < MAC2)
        {
            if (!getAll)
                return {1.94};
            matches.push_back(1.94);
        }

        if (MAL2 > UB2C5)
        {
            if (!getAll)
                return {6.38};
            matches.push_back(6.38);
        }
        if (MAC13 > MAC21 && MAC21 > MAC34
            && SEMC5 > MAC5 && SEMC8 > MAC8
            && SEMC13 < MAC13 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {6.26};
            matches.push_back(6.26);
        }

        if (SEMC5 > UB2C8 && SEMC5 > UB2C13 && SEMC5 > UB2C21)
        {
            if (!getAll)
                return {7.05};
            matches.push_back(7.05);
        }

        if (SEMC5 > UB2C8 && SEMC1 > UB2C8 && SEMC1 > MAC1 && (SEMC5 < UB2C13 || SEMC5 < UB2C21))
        {
            if (!getAll)
                return {7.01};
            matches.push_back(7.01);
        }

        if (SEMC1 > UBC1 && SEMC5 >= MAC5 && SEMC5 < UBC5 && UBC1 < SEMC5 && UB2C1 > SEMC5)
        {
            if (!getAll)
                return {6.72};
            matches.push_back(6.72);
        }

        if (C5_SEMTrend != -0.1 && SEMC5 > SEMC8 && SEMC5 > SEMC13 && MAL2 > SEMC5 && MAL2 > UBC5 && SEMC5 > UBC5)
        {
            if (!getAll)
                return {7.06};
            matches.push_back(7.06);
        }

        if (SEMC8 > UBC8 && MAC2 < UBC8 && MAC1 < UBC8 && SEMC3 > UBC8 && SEMC4 > UBC8 && SEMC5 > UBC8)
        {
            if (!getAll)
                return {4.29};
            matches.push_back(4.29);
        }

        if (SEMC21 < LBC21 && SEMC13 > UBC13 && SEMC8 > UBC8)
        {
            if (!getAll)
                return {4.31};
            matches.push_back(4.31);
        }

        if (LBC2 > UBC5)
        {
            if (!getAll)
                return {7.86};
            matches.push_back(7.86);
        }

        if (MAC1 > SEMC5 && MAL2 > SEMC5 && SEMC1 < MAC1 && MAL2 < MAC1 && MAC3 > MAC5 && MAC2 > MAC3 && MAC1 > MAC2 && SEMC5 > MAC5 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 > MAC5 && MAL2 > MAC3 && MAL2 > MAC2)
        {
            if (!getAll)
                return {7.89};
            matches.push_back(7.89);
        }

        if (MAC1 > SEMC5 && MAL2 <= SEMC5 && SEMC1 < MAC1 && MAL2 < MAC1 && MAC3 > MAC5 && MAC2 > MAC3 && MAC1 > MAC2 && SEMC5 > MAC5 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 > MAC5 && MAL2 > MAC3 && MAL2 > MAC2)
        {
            if (!getAll)
                return {7.88};
            matches.push_back(7.88);
        }

        if (SEMC5 > MAC5 && SEMC5 < UBC5 && C5_SEMTrend != -0.1 && SEMC1 > SEMC5 && SEMC1 > MAC1 && SEMC4 < MAC1 && MAL2 > MAC1 && MAL2 > MAC2 && MAL2 > MAC3 && MAL2 > MAC5 && MAL2 > SEMC5 && MAL2 > SEMC3 && MAC1 > MAC2 && MAC1 > MAC3 && SEMC1 > SEMC3 && SEMC1 > SEMC4 && SEMC2 > SEMC3 && SEMC2 > SEMC5 && MAC2 > MAC3 && SEMC2 > MAC2 && MAC3 < MAC5 && SEMC3 > SEMC5)
        {
            if (!getAll)
                return {7.91};
            matches.push_back(7.91);
        }

        if (SEMC4 > SEMC5 && MAC1 > UBC5 && MAC1 > UBC4 && SEMC4 < UBC4 && SEMC5 < UBC5 && C4_SEMTrend == 1 && C5_SEMTrend == 1)
        {
            if (!getAll)
                return {6.74};
            matches.push_back(6.74);
        }

        if (SEMC5 < MAC5 && MAL2 < MAC1 && SEMC1 < MAC1 && MAL2 < SEMC2 && C2_SEMShortTrend != 1 && MAL3 < SEMC1 && MAL3 < LBC1 && SEMC2 < MAC2)
        {
            if (!getAll)
                return {7.94};
            matches.push_back(7.94);
        }

        if (MAL2 > MAC5 && MAL2 > MAC1 && MAC1 > MAC5 && SEMC1 > MAC1 && SEMC1 > MAL2 && SEMC1 < SEMC8 && MAC2 < MAC5 && SEMC2 > MAC2 && SEMC2 < SEMC8 && MAC3 < MAC5 && SEMC3 > MAC3 && SEMC3 < SEMC8 && SEMC5 < MAC5 && SEMC5 < SEMC8)
        {
            if (!getAll)
                return {7.97};
            matches.push_back(7.97);
        }

        if (SEMC21 < LBC21 && SEMC13 < LBC13 && SEMC8 > MAC8 && SEMC5 < MAC5 && SEMC13 > SEMC21 && SEMC8 > SEMC21 && SEMC5 > SEMC21 && SEMC5 > SEMC13 && SEMC8 > SEMC13 && MAC5 > MAC8)
        {
            if (!getAll)
                return {6.35};
            matches.push_back(6.35);
        }

        if (MAC8 > UBC21 && SEMC21 > UBC21 && SEMC8 < MAC8 && SEMC13 > MAC13)
        {
            if (!getAll)
                return {6.64};
            matches.push_back(6.64);
        }

        if (SEMC2 > MAC2 && SEMC5 < MAC5 && MAL2 < MAC1 && SEMC1 < MAC1 && SEMC3 < MAC3 && SEMC4 < MAC4 && MAL2 < SEMC2)
        {
            if (!getAll)
                return {7.95};
            matches.push_back(7.95);
        }

        if (SEMC2 < MAC2 && SEMC5 < MAC5 && MAL2 < MAC1 && SEMC1 < MAC1 && SEMC3 < MAC3 && SEMC4 < MAC4 && MAL2 < SEMC2 && MAL3 < LB2C3 && SEMC3 > SEMC5 && SEMC4 > SEMC5)
        {
            if (!getAll)
                return {7.92};
            matches.push_back(7.92);
        }

        if (SEMC2 < MAC2 && SEMC5 < MAC5 && MAL2 < MAC1 && SEMC1 < MAC1 && SEMC3 < MAC3 && SEMC4 < MAC4 && MAL2 < SEMC2 && C3_SEMShortTrend != 1 && C2_SEMShortTrend != 1 && C2_MAC_Pivot_Trend == -1 && SEMC2 > LB2C4 && SEMC2 > LB2C8)
        {
            if (!getAll)
                return {7.96};
            matches.push_back(7.96);
        }

        if (MAL2 < LB2C5 && MAC3 > MAC13 && MAL2 >= MAC13 && (MAL3 > LBC1 || MAL3 > LB2C3) && SEMC3 < MAC3 && MAL2 > LB2C8)
        {
            if (!getAll)
                return {4.76};
            matches.push_back(4.76);
        }

        if (MAL1 < LB2C8 && MAL1 < LB2C5)
        {
            if (!getAll)
                return {4.78};
            matches.push_back(4.78);
        }

        if (MAL2 < LB2C8 && MAL2 < LB2C5) { 
            if (!getAll)
                return {4.77};
            matches.push_back(4.77);
        }

        if (MAL2 < LB2C5 && MAC3 > MAC13)
        {
            if (!getAll)
                return {7.98};
            matches.push_back(7.98);
        }

        if (SEMC5 < MAC1 && SEMC1 < UBC1 && MAC2 < LBC5 && SEMC8 < MAC2 && SEMC2 > SEMC5 && SEMC2 > SEMC3 && SEMC2 < MAC2)
        {
            if (!getAll)
                return {4.68};
            matches.push_back(4.68);
        }

        if (SEMC5 < LB2C13 && SEMC5 < LB2C21) { 

            if (!getAll)
                return {4.96};
            matches.push_back(4.96);
        }

        if (SEMC8 < LBC5 && SEMC13 < LBC8 && SEMC21 < LBC13 && SEMC34 < LBC21 && SEMC8 < SEMC13 && SEMC13 < SEMC21 && SEMC21 < SEMC34)
        {
            if (!getAll)
                return {7.28};
            matches.push_back(7.28);
        }

        if (UBC5 < LBC21 && SEMC21 < LBC21)
        {
            if (!getAll)
                return {7.63};
            matches.push_back(7.63);
        }

        if (SEMC8 > SEMC13 && (SEMC8 > LBC8 || SEMC13 > LBC8) && SEMC13 < LBC13 && SEMC13 < SEMC21 && SEMC21 < MAC21 && SEMC5 < LBC5 && SEMC5 < LBC8)
        {
            if (!getAll)
                return {4.69};
            matches.push_back(4.69);
        }

        if (MAC5 < LBC89 && SEMC13 > MAC5)
        {
            if (!getAll)
                return {4.72};
            matches.push_back(4.72);
        }

        if (SEMC13 < MAC3 && SEMC8 < MAC2 && SEMC5 < MAC1 && SEMC5 < LBC3)
        {
            if (!getAll)
                return {4.65};
            matches.push_back(4.65);
        }

        if (SEMC5 < LBC5 && UBC1 < SEMC5)
        {
            if (!getAll)
                return {4.57};
            matches.push_back(4.57);
        }

        if (SEMC3 < MAC3 && UBC1 < SEMC3)
        {
            if (!getAll)
                return {4.56};
            matches.push_back(4.56);
        }

        if (MAC2 > MAC3 && MAC3 > MAC5 && MAC1 > MAC5 && UBC1 < MAC2 && SEMC1 > MAC1)
        {
            if (!getAll)
                return {4.49};
            matches.push_back(4.49);
        }

        if (MAC5 > MAC89 && MAC13 > MAC89 && MAC21 > MAC89 && MAC5 < MAC13 && MAC13 < MAC21 && SEMC21 < LBC21 && SEMC13 < LBC13)
        {
            if (!getAll)
                return {4.59};
            matches.push_back(4.59);
        }

        if (SEMC5 < LB2C89 && SEMC13 < LB2C89 && SEMC5 < SEMC13 && SEMC5 < SEMC21 && SEMC8 < SEMC13)
        {
            if (!getAll)
                return {4.42};
            matches.push_back(4.42);
        }

        if (MAC2 < MAC3 && MAC3 < MAC5 && MAC1 < MAC5 && SEMC5 < LBC5 && SEMC8 < LBC8 && SEMC13 < LBC13 && UBC1 < MAC2)
        {
            if (!getAll)
                return {4.41};
            matches.push_back(4.41);
        }

        if (UBC5 < MAC8 && MAC5 < MAC8 && MAC8 < MAC13 && MAC21 < LBC89 && MAC5 < LBC89 && MAC8 < LBC89 && SEMC5 > SEMC8)
        {
            if (!getAll)
                return {4.62};
            matches.push_back(4.62);
        }

        if (MAL2 > MAC13 && SEMC13 < LBC13)
        {
            if (!getAll)
                return {4.39};
            matches.push_back(4.39);
        }

        if (MAL2 > MAC3 && SEMC2 > MAC2 && SEMC3 > MAC3 && (SEMC2 > SEMC3 || SEMC3 > SEMC4) && SEMC2 > SEMC5 && SEMC5 > SEMC8 && SEMC5 > SEMC13 && SEMC5 > SEMC21 && SEMC8 > SEMC13 && (MAL2 > MAC2 || MAL2 > SEMC5) && SEMC21 < LBC21 && SEMC13 < LBC13)
        {
            if (!getAll)
                return {4.54};
            matches.push_back(4.54);
        }

        if (SEMC8 < LBC8 && SEMC5 < LBC5 && SEMC3 < LBC3 && SEMC2 < LBC2 && SEMC1 < LBC1 && MAL2 > MAC89 && SEMC13 < LBC13 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {4.37};
            matches.push_back(4.37);
        }

        if (MAC21 < MAC89 && MAC21 > LBC89 && SEMC21 < MAC21 && MAC13 < MAC89 && SEMC13 > MAC13 && SEMC89 < MAC89 && SEMC21 < SEMC89 && SEMC13 > SEMC21)
        {
            if (!getAll)
                return {7.32};
            matches.push_back(7.32);
        }

        if (SEMC8 < LBC8 && SEMC5 < LBC5 && SEMC3 < LBC3 && SEMC2 < LBC2 && SEMC1 < LBC1 && MAL2 > MAC89 && SEMC13 < MAC13 && SEMC8 < LBC5 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {4.53};
            matches.push_back(4.53);
        }

        if (SEMC8 > UBC8 && SEMC21 < LBC21)
        {
            if (!getAll)
                return {4.32};
            matches.push_back(4.32);
        }

        if (MAL2 > MAC21 && SEMC21 < LBC21 && SEMC8 < UBC8)
        {
            if (!getAll)
                return {4.28};
            matches.push_back(4.28);
        }

        if (SEMC8 > UBC8 && MAL2 > UBC8 && C5_SEMTrend == 1.1 && C4_SEMTrend == 1.1 && MAL2 > SEMC8 && MAL2 > SEMC5 && MAL2 > SEMC4 && SEMC2 > SEMC3)
        {
            if (!getAll)
                return {4.27};
            matches.push_back(4.27);
        }

        if (SEMC8 > UBC8 && C3_SEMTrend != -0.1 && SEMC3 < UBC3 && MAL2 > SEMC8 && MAL2 > SEMC3 && MAL2 > SEMC5)
        {
            if (!getAll)
                return {4.25};
            matches.push_back(4.25);
        }

        if (SEMC8 > UBC8 && MAL2 > UBC8 && C3_C13_Flag_Trend_Lower == 1 && C5_C21_Flag_Trend_Lower == -1 && MAC5 > MAC89)
        {
            if (!getAll)
                return {4.19};
            matches.push_back(4.19);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && C5_C21_Flag_Trend_Lower == -1 && MAC3 < MAC13 && SEMC13 < UBC13)
        {
            if (!getAll)
                return {4.33};
            matches.push_back(4.33);
        }

        if (SEMC21 < LBC21 && SEMC13 < LBC13 && MAL2 > MAC89)
        {
            if (!getAll)
                return {4.35};
            matches.push_back(4.35);
        }

        if (SEMC21 > UBC21 && MAL2 < LB2C8 && MAL2 < LB2C13)
        {
            if (!getAll)
                return {7.57};
            matches.push_back(7.57);
        }

        if (SEMC21 > UBC21 && SEMC13 < MAC13)
        {
            if (!getAll)
                return {7.65};
            matches.push_back(7.65);
        }

        if (SEMC21 > MAC21 && SEMC21 < UBC21 && SEMC13 < LBC13 && MAC21 > MAC89 && MAC13 > MAC89)
        {
            if (!getAll)
                return {7.53};
            matches.push_back(7.53);
        }

        if (SEMC21 < MAC21 && SEMC21 > LBC21 && SEMC13 < LBC13 && MAC21 > MAC89)
        {
            if (!getAll)
                return {7.44};
            matches.push_back(7.44);
        }

        if (SEMC21 < LBC21 && SEMC13 > LBC13 && SEMC13 < MAC13 && SEMC13 > SEMC21 && SEMC34 > LBC34)
        {
            if (!getAll)
                return {7.46};
            matches.push_back(7.46);
        }

        if (SEMC13 > UBC13 && SEMC8 > UBC8 && SEMC21 > UBC21 && C21_UBLB2_Dir == 1) { 
			
            if (!getAll)
                return {7.77};
            matches.push_back(7.77);
        }

        if (SEMC21 > UBC21 && SEMC13 > MAC13 && C21_UBLB2_Dir == 1)
        {
            if (!getAll)
                return {7.76};
            matches.push_back(7.76);
        }

        if (SEMC5 > UBC5 && SEMC8 < UBC8 && SEMC8 > MAC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && SEMC21 < MAC21 && SEMC21 > LBC21)
        {
            if (!getAll)
                return {7.23};
            matches.push_back(7.23);
        }

        if (SEMC5 < UBC5 && SEMC5 > MAC5 && SEMC8 < UBC8 && SEMC8 > MAC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && SEMC21 < MAC21 && SEMC21 > LBC21)
        {
            if (!getAll)
                return {7.21};
            matches.push_back(7.21);
        }

        if (SEMC5 < UBC5 && SEMC5 > MAC5 && SEMC8 > UBC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && SEMC21 < MAC21 && SEMC21 > LBC21)
        {
            if (!getAll)
                return {7.18};
            matches.push_back(7.18);
        }

        if (SEMC5 > UBC5 && SEMC8 > UBC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && SEMC21 < MAC21 && SEMC21 > LBC21)
        {
            if (!getAll)
                return {7.22};
            matches.push_back(7.22);
        }

        if (SEMC5 > UBC5 && SEMC1 < LBC1 && SEMC2 > UBC2)
        {
            if (!getAll)
                return {7.11};
            matches.push_back(7.11);
        }

        if (SEMC13 > MAC13 && SEMC13 < UBC13 && SEMC21 > MAC21 && SEMC21 < UBC21 && C13_SEMTrend != -0.1 && SEMC13 > SEMC21)
        {
            if (!getAll)
                return {7.34};
            matches.push_back(7.34);
        }

        if (LB2C1 > UBC4)
        {
            if (!getAll)
                return {7.04};
            matches.push_back(7.04);
        }

        if (SEMC5 > UBC5 && SEMC8 > MAC8 && SEMC8 < UBC8 && SEMC3 > SEMC8 && C8_SEMTrend != -0.1)
        {
            if (!getAll)
                return {7.14};
            matches.push_back(7.14);
        }

        if (MAC21 < MAC89 && MAC21 > LBC89 && SEMC21 < MAC21 && SEMC89 < MAC89 && SEMC5 > LBC5)
        {
            if (!getAll)
                return {7.17};
            matches.push_back(7.17);
        }

        if (SEMC5 > MAC5 && SEMC5 < UBC5 && SEMC8 > MAC8 && SEMC8 < UBC8 && SEMC5 >= SEMC8 && C8_SEMTrend != -0.1 && C5_SEMTrend != -0.1)
        {
            if (!getAll)
                return {7.12};
            matches.push_back(7.12);
        }

        if (MAC2 > UBC8 && MAL2 < LBC2)
        {
            if (!getAll)
                return {7.25};
            matches.push_back(7.25);
        }

        if (MAL2 > LB2C5 && MAL2 < LB2C8)
        {
            if (!getAll)
                return {6.56};
            matches.push_back(6.56);
        }

        if (MAC5 > UBC21 && SEMC21 > UBC21 && SEMC5 < MAC5 && SEMC8 > MAC8 && SEMC13 > MAC13)
        {
            if (!getAll)
                return {6.65};
            matches.push_back(6.65);
        }

        if (LB2C2 > MAC3)
        {
            if (!getAll)
                return {6.52};
            matches.push_back(6.52);
        }

        if (C8_SEMTrend != -0.1 && SEMC8 > SEMC13 && MAL2 > SEMC8 && MAL2 > UBC8 && SEMC8 > UBC8)
        {
            if (!getAll)
                return {6.79};
            matches.push_back(6.79);
        }

        if (MAC2 > UBC5 && MAC3 > UBC8)
        {
            if (!getAll)
                return {7.83};
            matches.push_back(7.83);
        }

        if (SEMC5 < LBC5 && SEMC8 < MAC8 && SEMC13 < UBC13 && SEMC13 > MAC13 && C13_SEMTrend == -0.1 && SEMC21 > UBC21 && C13_SEMTrend == -0.1 && SEMC13 < SEMC21)
        {
            if (!getAll)
                return {6.48};
            matches.push_back(6.48);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC5 < MAC5)
        {
            if (!getAll)
                return {6.47};
            matches.push_back(6.47);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC3 < MAC3)
        {
            if (!getAll)
                return {6.46};
            matches.push_back(6.46);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC2 < MAC2)
        {
            if (!getAll)
                return {6.45};
            matches.push_back(6.45);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC1 < MAC1 && MAC3 < MAC5)
        {
            if (!getAll)
                return {6.44};
            matches.push_back(6.44);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC1 < MAC1 && MAL2 < MAC5)
        {
            if (!getAll)
                return {6.43};
            matches.push_back(6.43);
        }

        if (C3_C13_Flag_Trend_Lower == 1 && MAC1 > MAC3 && MAC2 > MAC3 && MAC1 > MAC2 && C5_Pivot_Status != -2 && SEMC1 < MAC1 && MAL2 < MAC3)
        {
            if (!getAll)
                return {6.42};
            matches.push_back(6.42);
        }

        if (SEMC5 < LBC5 && SEMC8 < LBC8 && SEMC13 < UBC13 && SEMC13 > LBC13 && SEMC21 > MAC21 && C21_SEMTrend == -0.1 && SEMC13 < SEMC21)
        {
            if (!getAll)
                return {6.41};
            matches.push_back(6.41);
        }

        if (LB2C1 > MAC2)
        {
            if (!getAll)
                return {6.51};
            matches.push_back(6.51);
        }

        if (SEMC21 < LBC21 
            && SEMC89 > MAC89 && MAC21 > MAC89
            && MAL2 <= MAC89 && MAC8 < MAC89)
        {
            if (!getAll)
                return {7.41};
            matches.push_back(7.41);
        }

        if (MAC13 < MAC21 && SEMC21 < MAC21 && SEMC21 > LBC21  
            && SEMC13 < MAC13 && SEMC13 > LBC13
            && SEMC8 < MAC8 && SEMC8 > LBC8
            && SEMC13 < SEMC21 && SEMC8 < SEMC21
            && MAL2 < MAC5 && MAL2 > LBC5)
        {
            if (!getAll)
                return {6.27};
            matches.push_back(6.27);
        }

        if (MAC13 > MAC21 && MAC21 > MAC34 
            && (LB2C13 > MAC34 || LBC21 > MAC34)
            && SEMC13 < MAC13 && SEMC21 > MAC21)
        {
            if (!getAll)
                return {6.29};
            matches.push_back(6.29);
        }


        if (SEMC34 < MAC34 && SEMC21 < MAC21 && SEMC13 < MAC13  
            && SEMC34 > MAC89 && SEMC21 > MAC89 && SEMC13 > MAC89
            && SEMC5 > MAC89 && MAC1 > MAC89
            && LB2C34 > MAC89)
        {
            if (!getAll)
                return {6.28};
            matches.push_back(6.28);
        }

        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        


        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        
        
        

        
        
        
        
        
        

        
        
        
        
        
        
        
        
        
        
        
        
        
        
        

        if (MAL2 > MAC21)
        {
            if (!getAll)
                return {9.16};
            matches.push_back(9.16);
        }

        if(matches.empty()) matches.push_back(9.15);
        return matches;
    
}
inline Trigger trigger_value(const Context& context,double basicTrigger) {

        const auto& cClose = context.cClose;
        const auto& cHigh = context.cHigh;
        const auto& MAC1 = context.MAC1;
        const auto& MAC13 = context.MAC13;
        const auto& MAC2 = context.MAC2;
        const auto& MAC21 = context.MAC21;
        const auto& MAC3 = context.MAC3;
        const auto& MAC4 = context.MAC4;
        const auto& MAC5 = context.MAC5;
        const auto& MAC8 = context.MAC8;
        const auto& MAC34 = context.MAC34;
        const auto& MAC55 = context.MAC55;
        const auto& MAC89 = context.MAC89;
        const auto& MAL1 = context.MAL1;
        const auto& MAL2 = context.MAL2;
        const auto& MAL3 = context.MAL3;
        const auto& SEMC1 = context.SEMC1;
        const auto& SEMC13 = context.SEMC13;
        const auto& SEMC34 = context.SEMC34;
        const auto& SEMC2 = context.SEMC2;
        const auto& SEMC21 = context.SEMC21;
        const auto& SEMC3 = context.SEMC3;
        const auto& SEMC4 = context.SEMC4;
        const auto& SEMC5 = context.SEMC5;
        const auto& SEMC8 = context.SEMC8;
        const auto& SEML1 = context.SEML1;
        const auto& SEML2 = context.SEML2;
        const auto& SEML3 = context.SEML3;
        const auto& SEMC55 = context.SEMC55;
        const auto& SEMC89 = context.SEMC89;
        const auto& LB2C13 = context.LB2C13;
        const auto& LB2C21 = context.LB2C21;
        const auto& LB2C3 = context.LB2C3;
        const auto& LB2C4 = context.LB2C4;
        const auto& LB2C5 = context.LB2C5;
        const auto& LB2C8 = context.LB2C8;
        const auto& LB2C89 = context.LB2C89;
        const auto& UBC1 = context.UBC1;
        const auto& UBL1 = context.UBL1;
        const auto& LBC1 = context.LBC1;
        const auto& LBC13 = context.LBC13;
        const auto& LBC34 = context.LBC34;
        const auto& LBC89 = context.LBC89;
        const auto& LBC2 = context.LBC2;
        const auto& LBC21 = context.LBC21;
        const auto& LBC3 = context.LBC3;
        const auto& LBC4 = context.LBC4;
        const auto& LBC5 = context.LBC5;
        const auto& LBC8 = context.LBC8;
        const auto& UB2C1 = context.UB2C1;
        const auto& UB2C2 = context.UB2C2;
        const auto& UB2C5 = context.UB2C5;
        const auto& UBC13 = context.UBC13;
        const auto& UBC2 = context.UBC2;
        const auto& UBC3 = context.UBC3;
        const auto& UBC4 = context.UBC4;
        const auto& UBC5 = context.UBC5;
        const auto& UBC7 = context.UBC7;
        const auto& UBC8 = context.UBC8;
        const auto& UBC9 = context.UBC9;
        const auto& UBH2 = context.UBH2;
        const auto& UBC21 = context.UBC21;
        const auto& UBL2 = context.UBL2;
        const auto& UB2C13 = context.UB2C13;
        const auto& UB2C21 = context.UB2C21;
        const auto& UB2C3 = context.UB2C3;
        const auto& UB2C8 = context.UB2C8;
        const auto& UB2C4 = context.UB2C4;
        const auto& C13_SEMTrend = context.C13_SEMTrend;
        const auto& C3_SEMTrend = context.C3_SEMTrend;
        const auto& C1_C2_S_Cont_MAC = context.C1_C2_S_Cont_MAC;
        const auto& C1_C3_S_Cont_MAC = context.C1_C3_S_Cont_MAC;
        const auto& L1_C3_S_cont_MAC = context.L1_C3_S_cont_MAC;
        const auto& C1_C5_Conf_SEMs = context.C1_C5_Conf_SEMs;
        const auto& C1_C5_LLB2_Cont_UB1 = context.C1_C5_LLB2_Cont_UB1;
        const auto& C1_C5_S_Cont_LB1 = context.C1_C5_S_Cont_LB1;
        const auto& C3_C13_S_Cont_LB1 = context.C3_C13_S_Cont_LB1;
        const auto& C1_MAC_Pivot_Trend = context.C1_MAC_Pivot_Trend;
        const auto& C1_SEMTrend = context.C1_SEMTrend;
        const auto& C21_MajorTrend = context.C21_MajorTrend;
        const auto& C21_Pivot_Status = context.C21_Pivot_Status;
        const auto& C13_Pivot_Status = context.C13_Pivot_Status;
        const auto& C2_C3_S_Cont_MAC = context.C2_C3_S_Cont_MAC;
        const auto& C2_C4_S_Cont_MAC = context.C2_C4_S_Cont_MAC;
        const auto& C2_C5_Conf_MAs = context.C2_C5_Conf_MAs;
        const auto& C2_C8_L_Cont_UB2 = context.C2_C8_L_Cont_UB2;
        const auto& C2_MAC_Pivot_Trend = context.C2_MAC_Pivot_Trend;
        const auto& C2_Pivot_Status_Long = context.C2_Pivot_Status_Long;
        const auto& C2_Pivot_Status_Odd = context.C2_Pivot_Status_Odd;
        const auto& C2_SEMShortTrend = context.C2_SEMShortTrend;
        const auto& C2_SEMTrend = context.C2_SEMTrend;
        const auto& C3_C13_Flag_Trend_Lower = context.C3_C13_Flag_Trend_Lower;
        const auto& C3_C5_L_Cont_UB1 = context.C3_C5_L_Cont_UB1;
        const auto& C3_C5_S_Cont_LB1 = context.C3_C5_S_Cont_LB1;
        const auto& C3_C5_S_Cont_MAC = context.C3_C5_S_Cont_MAC;
        const auto& C3_C8_L_Cont_UB2 = context.C3_C8_L_Cont_UB2;
        const auto& C3_C8_S_Cont_LB1 = context.C3_C8_S_Cont_LB1;
        const auto& C3_SEMShortTrend = context.C3_SEMShortTrend;
        const auto& C5_C13_L_Cont_UB2 = context.C5_C13_L_Cont_UB2;
        const auto& C5_C21_Flag_Trend_Lower = context.C5_C21_Flag_Trend_Lower;
        const auto& C5_C8_S_Cont_MAC = context.C5_C8_S_Cont_MAC;
        const auto& C2_C8_MAS_LB1C_Cont_MAC = context.C2_C8_MAS_LB1C_Cont_MAC;
        const auto& C5_MAC_Pivot_Trend = context.C5_MAC_Pivot_Trend;
        const auto& C5_Pivot_Status = context.C5_Pivot_Status;
        const auto& C5_Pivot_Status_Long = context.C5_Pivot_Status_Long;
        const auto& C5_Pivot_Status_Odd = context.C5_Pivot_Status_Odd;
        const auto& C5_SEMShortTrend = context.C5_SEMShortTrend;
        const auto& C5_SEMTrend = context.C5_SEMTrend;
        const auto& C4_SEMTrend = context.C4_SEMTrend;
        const auto& L1_C1_S_Cont_LB1 = context.L1_C1_S_Cont_LB1;
        const auto& L1_C2_S_Cont_LB1 = context.L1_C2_S_Cont_LB1;
        const auto& L1_C2_S_Cont_MAC = context.L1_C2_S_Cont_MAC;
        const auto& L1_C2_S_Cont_SEM = context.L1_C2_S_Cont_SEM;
        const auto& L2_MAC_Pivot_Trend = context.L2_MAC_Pivot_Trend;
        const auto& C2_MAC_SupRes = context.C2_MAC_SupRes;
        const auto& C5_MAC_SupRes = context.C5_MAC_SupRes;
        const auto& L2_MAC_SupRes = context.L2_MAC_SupRes;
        const auto& C8_SEMTrend = context.C8_SEMTrend;
        const auto& C1_UBLB2_Dir = context.C1_UBLB2_Dir;
        const auto& C21_UBLB1_Dir = context.C21_UBLB1_Dir;
        const auto& C21_UBLB2_Dir = context.C21_UBLB2_Dir;
        const auto& C2_UBLB1_Dir = context.C2_UBLB1_Dir;
        const auto& C2_UBLB2_Dir = context.C2_UBLB2_Dir;
        const auto& C3_UBLB1_Dir = context.C3_UBLB1_Dir;
        const auto& C4_UBLB1_Dir = context.C4_UBLB1_Dir;
        const auto& C4_UBLB2_Dir = context.C4_UBLB2_Dir;
        const auto& C5_UBLB1_Dir = context.C5_UBLB1_Dir;
        const auto& C5_UBLB2_Dir = context.C5_UBLB2_Dir;
        const auto& C8_UBLB1_Dir = context.C8_UBLB1_Dir;
        const auto& C8_UBLB2_Dir = context.C8_UBLB2_Dir;
        const auto& L1_UBLB1_Dir = context.L1_UBLB1_Dir;
        const auto& pC1_UBLB2_Dir = context.pC1_UBLB2_Dir;
        const auto& pL1_UBLB2_Dir = context.pL1_UBLB2_Dir;
        const auto& C13_UBLB1_Dir = context.C13_UBLB1_Dir;
        const auto& pC1_UBLB1_Dir = context.pC1_UBLB1_Dir;
        const auto& C3_SEM_MA_ConfBreak = context.C3_SEM_MA_ConfBreak;
        const auto& C8_SEM_MA_ConfBreak = context.C8_SEM_MA_ConfBreak;
        const auto& C4_C12_Lower = context.C4_C12_Lower;
        const auto& pC2_C5_LLB2_Cont_MAC = context.pC2_C5_LLB2_Cont_MAC;
        const auto& LB2C2 = context.LB2C2;
        const auto& C3_C5_LLB2_Cont_MAC = context.C3_C5_LLB2_Cont_MAC;
        const auto& LB2C1 = context.LB2C1;
        const auto& C13_UBLB2_Dir = context.C13_UBLB2_Dir;
        const auto& C3_UBLB2_Dir = context.C3_UBLB2_Dir;
        const auto& C5_C13_S_Cont_MAC = context.C5_C13_S_Cont_MAC;
        const auto& cParam = context.cParam;
        if (basicTrigger == 6.66)
        {
            if (MAL2 < MAC13)
            {
                if (SEMC8 < SEMC13 && MAL2 < MAC1 && (MAL2 < SEMC2 || MAL2 < SEMC3))
                {
                    return Trigger{6.6649, -6.6649, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC5 && SEMC3 < LBC3 && SEMC2 < MAC2 && SEMC1 < MAC1)
                {
                    return Trigger{6.6699, 6.6699, StartRule_6_6699, nullptr, true};
                }
                else
                {
                    return Trigger{6.6619, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC5 > UBC13)
            {
                if (SEMC5 <= LBC5)
                {
                    if (MAL2 < LBC5 && MAL2 < MAC1 && (MAL2 < SEMC2 || MAL2 < SEMC3))
                    {
                        return Trigger{6.6648, -6.6648, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6618, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < MAC8)
                {
                    return Trigger{6.6698, 6.6698, nullptr, nullptr, true};
                }
                else if (MAL1 > MAC8 && MAL2 > MAC8 && MAL3 > MAC8 && MAL2 < MAC1 && MAL2 < MAC5 && (MAL2 < SEMC2 || MAL2 < SEMC3))
                {
                    return Trigger{6.6647, -6.6647, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6617, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= UBC21)
            {
                if (MAL2 >= SEMC5)
                {
                    if ((MAL2 > UBC5 || MAL2 > UBC8) || (MAL1 > UBC5 || MAL1 > UBC8) || (MAL3 > UBC5 || MAL3 > UBC8))
                    {
                        return Trigger{6.6697, 6.6697, StartRule_6_6697, nullptr, true};
                    }
                    else if (MAL2 > MAC5)
                    {
                        if (MAC2 < MAC3)
                        {
                            return Trigger{6.6646, -6.6646, nullptr, nullptr, true};
                        }
                        else if (MAC2 >= MAC3)
                        {
                            return Trigger{6.6645, -6.6645, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 <= MAC5 && MAL2 >= LBC5)
                    {
                        if (SEMC1 <= MAC1 && SEMC2 < UBC2)
                        {
                            return Trigger{6.6696, 6.6696, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > MAC1 && MAL2 < SEMC1)
                        {
                            return Trigger{6.6644, -6.6644, nullptr, nullptr, true};
                        }
                        else if (SEMC2 > UBC2 && MAC2 < MAC3 && MAC1 < MAC5)
                        {
                            return Trigger{6.6643, -6.6643, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.6609, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < LBC5)
                    {
                        return Trigger{6.6642, -6.6642, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6616, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < SEMC5)
                {
                    if (SEMC8 > UBC8 && MAL2 > LBC5 && SEMC1 <= MAC1 && SEMC2 <= MAC2 && SEMC3 <= MAC3)
                    {
                        return Trigger{6.6695, 6.6695, nullptr, nullptr, true};
                    }
                    else if (MAL2 < LBC5)
                    {
                        return Trigger{6.6641, -6.6641, nullptr, nullptr, true};
                    }
                    else if ((MAL2 < SEMC1 || MAL2 < SEMC2) && (SEMC1 > MAC1 || SEMC2 > MAC2))
                    {
                        return Trigger{6.6639, -6.6639, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6615, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.6614, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < UBC21)
            {
                if (SEMC8 > UBC8)
                {
                    if (MAC8 >= UBC21)
                    {
                        return Trigger{6.6694, 6.6694, StartRule_6_6694, nullptr, true};
                    }
                    else if (C8_UBLB1_Dir == 1)
                    {
                        return Trigger{6.6693, 6.6693, nullptr, nullptr, true};
                    }
                    else if (C8_UBLB1_Dir == -1 && MAL2 < MAC1 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC1) && MAL2 < LBC2)
                    {
                        return Trigger{6.6638, -6.6638, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6613, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 >= MAC8)
                {
                    if (C8_UBLB1_Dir == 1)
                    {
                        return Trigger{6.6692, 6.6692, nullptr, nullptr, true};
                    }
                    else if (MAL2 < MAL1 && MAL2 < MAC1 && MAL2 < MAC5 && MAL2 < SEMC2 && MAL2 < SEMC3)
                    {
                        return Trigger{6.6637, -6.6637, nullptr, nullptr, true};
                    }
                    else if (MAL2 < MAL1 && MAL2 < MAC1 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 < SEMC3)
                    {
                        return Trigger{6.6636, -6.6636, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6612, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < LBC5 && MAL2 < SEMC5)
                {
                    return Trigger{6.6635, -6.6635, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6611, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.99) { 

            
            if (MAC3 > LBC13)
            {
                if (MAL2 > SEMC21 || MAC1 > SEMC21)
                {
                    return Trigger{4.9999, 4.9999, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC13)
                {
                    return Trigger{4.9998, 4.9998, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC13 && MAL2 > LBC13)
                {
                    return Trigger{4.9919, 0, nullptr, nullptr, true};
                }
                else if (MAL2 <= LBC13)
                {
                    if (SEMC8 < LBC5 && SEMC13 > MAC13)
                    {
                        return Trigger{4.9997, 4.9997, nullptr, nullptr, true};
                    }
                    else if (SEMC8 < LBC5 && MAC2 > LBC13)
                    {
                        return Trigger{4.9996, 4.9996, nullptr, nullptr, true};
                    }
                    else if (SEMC8 > LBC13 && SEMC8 > LBC5 && SEMC13 < MAC13)
                    {
                        return Trigger{4.9995, 4.9995, nullptr, nullptr, true};
                    }
                    else if (SEMC8 > LBC5 && SEMC13 > MAC13)
                    {
                        return Trigger{4.9949, -4.9949, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.9918, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.9917, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 <= LBC13)
            {
                if (SEMC13 < LBC13)
                {
                    if (SEMC2 < LB2C5 && MAL2 < SEMC5 && MAL2 > LB2C5 && SEMC3 < SEMC5
                    && SEMC3 < SEMC4 && SEMC4 < SEMC5 && SEMC3 < MAL1)
                    {
                        if (SEMC1 < SEMC2)
                        {
                            return Trigger{4.9994, 4.9994, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.9916, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC13 < MAC3 && SEMC8 > SEMC13 && SEMC8 > LBC5 && SEMC2 < LB2C5
                    && (MAL3 > LBC1 || MAL3 > MAL2))
                    {
                        return Trigger{4.9993, 4.9993, nullptr, nullptr, true};
                    }
                    else if ((SEMC13 < MAC3 || SEMC13 < LBC8) && SEMC8 < LBC5 && SEMC1 < LB2C2 && SEMC2 < LB2C5)
                    {
                        return Trigger{4.9992, 4.9992, nullptr, nullptr, true};
                    }
                    else if (SEMC13 > MAC3)
                    {
                        if (SEMC8 < SEMC13 && SEMC13 < SEMC21)
                        {
                            return Trigger{4.9948, -4.9948, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.9915, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC13 <= MAC3)
                    {
                        if (SEMC1 > LB2C2)
                        {
                            return Trigger{4.9947, -4.9947, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.9914, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{4.9913, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC13 >= LBC13)
                {
                    if (SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC3 < SEMC5 && SEMC5 < SEMC8)
                    {
                        return Trigger{4.9991, 4.9991, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.9912, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.9911, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.98) { 
			
				
				
			if(MAC5 < MAC21 && MAC8 < MAC21)
        {
				if( SEMC3 > LB2C13 || SEMC3 > LB2C21 || SEMC3 > LB2C8 )
				{
					if(SEMC1 < LB2C2)
            {
                return Trigger{4.9899, 4.9899, nullptr, nullptr, true};
            }
					else if(MAC1 < LBC3)
					{
						return Trigger{4.9849, -4.9849, nullptr, nullptr, true};
					}
					else if(SEMC2 < LBC3 && SEMC2 > LBC1 && MAL2 < SEMC2 && SEMC5 < LBC5)
					{
						return Trigger{4.9848, -4.9848, nullptr, nullptr, true};
					}
					else if(SEMC5 < LBC5 && MAC2 < LBC5)
					{
						return Trigger{4.9847, -4.9847, nullptr, nullptr, true};
					}
					else 
					{
						return Trigger{4.9819, 0, nullptr, nullptr, true};
					}
				}
				else if(SEMC3 < LB2C13 && SEMC3 < LB2C21 && SEMC3 < LB2C8)
				{
					if(SEMC5 < LB2C13 && SEMC5 < LB2C21)
					{
						if(SEMC5 < LB2C8 && SEMC2 < LB2C4 && SEMC1 < LB2C3)
            {
                return Trigger{4.9898, 4.9898, nullptr, nullptr, true};
            }
						else if(SEMC2 < LB2C3 )
            {
                return Trigger{4.9897, 4.9897, nullptr, nullptr, true};
            }
						else if(SEMC4 < LBC1 && SEMC3 < LBC1 && SEMC2 < LBC1)
            {
                return Trigger{4.9896, 4.9896, nullptr, nullptr, true};
            }
						else if(SEMC1 < LBC1 && SEMC2 < LBC1 && SEMC3 < LBC1 && SEML2 < LBC1 && SEML1 < LBC1)
            {
							return Trigger{4.9895, 4.9895, nullptr, nullptr, true};
                    }
						else if(MAC1 < LBC3)
                    {
							return Trigger{4.9846, -4.9846, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.9818, 0, nullptr, nullptr, true};
                    }
                }
					else if(SEMC5 > LB2C13 || SEMC5 > LB2C21)
                {
						if(SEMC2 < LB2C5)
                    {
							if(MAL2 < LB2C5 || MAL3 < LB2C4)
							{
								return Trigger{4.9894, 4.9894, nullptr, nullptr, true};
							}
							else if(MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC4)
							{
								return Trigger{4.9893, 4.9893, nullptr, nullptr, true};
                    }
							else if(SEMC4 > LBC2 || SEMC4 > LB2C8)
                    {
                        return Trigger{4.9845, -4.9845, nullptr, nullptr, true};
                    }
							else 
							{
								return Trigger{4.9817, 0, nullptr, nullptr, true};
							}
						}
						else if(SEMC2 >= LB2C5)
						{
							if(SEMC4 < LB2C8 && SEMC4 < LB2C21 && SEMC4 < LB2C13)
							{								
								return Trigger{4.9892, 4.9892, nullptr, nullptr, true}; 
							}
							else if(UBC1 > SEMC5)
                    {
                        return Trigger{4.9844, -4.9844, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.9816, 0, nullptr, nullptr, true};
                    }
                }
                    }
                    }
                }
            }
        


        if (basicTrigger == 4.97) {
			
					return Trigger{4.9798, 4.9798, nullptr, nullptr, true};


				
				
					
					
						
					
					
					
						
					
				
				
				
					
				
				
				
					
				

			
            
            
                
            
            
            
                
            
            
            
                
            
            
            
                
            
            
            
                
                
                    
                
                
                
                    
                
            
            
            
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                
            
            
            
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                
            
            
            
                
                
                    
                    
                        
                        
                            
                        
                        
                        
                            
                        
                        
                        
                            
                            
                                
                            
                            
                            
                                
                            
                        
                        
                        
                            
                        
                    
                    
                    
                        
                        
                            
                        
                        
                        
                            
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                
            
            
            
                
                
                    
                
                
                
                    
                
            
            
            
                
                
                    
                    
                        
                        
                            
                        
                        
                        
                            
                        
                        
                        
                            
                            
                                
                            
                            
                            
                                
                            
                        
                    
                    
                    
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                
            
        }


        if (basicTrigger == 4.96) { 

				
				
            if (SEMC21 < LBC8 && SEMC13 > LBC13)
        {
				return Trigger{4.9685, 4.9685, nullptr, nullptr, true};  
            }
            else if (SEMC8 > SEMC13 && (SEMC8 > LBC8 || SEMC13 > LBC8) && SEMC13 < LBC13 && SEMC13 < SEMC21 && SEMC21 < MAC21 && SEMC5 < LBC5 && SEMC5 < LBC8)
            {
                return Trigger{4.9649, -4.9649, nullptr, nullptr, true};
            }
            else if (SEMC8 < LBC8 && SEMC8 < LBC13 && MAC3 < LBC13 && SEMC5 < LBC5 && SEMC5 < LBC8 && SEMC13 > LBC13 && SEMC21 > MAC21 && SEMC3 > LB2C5 && SEMC13 > MAC3)
            {
                return Trigger{4.9648, -4.9648, nullptr, nullptr, true};
            }
            else if (SEMC5 < LB2C8)
            {
				if (SEMC21 < LBC8 && SEMC13 > LBC8)
				{
					return Trigger{4.9619, 0, nullptr, nullptr, true}; 
				}
				else if(MAL2 > LBC3 && MAL1 > LBC3 && MAC1 > LBC3)
				{
					if(SEMC2 <= MAC2)
                {
                    return Trigger{4.9699, 4.9699, nullptr, nullptr, true};
                }
					if(SEMC2 > MAC2)
                {
						return Trigger{4.9618, 0, nullptr, nullptr, true};
                }
                }
				else if(MAL2 < LBC3 && MAL1 < LBC3 && MAC1 < LBC3)
                {
                    return Trigger{4.9647, -4.9647, nullptr, nullptr, true};
                }
				else if(MAL2 < LBC3)
                {
                    return Trigger{4.9646, -4.9646, nullptr, nullptr, true};
                }
                else
                {
					return Trigger{4.9617, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < LB2C13 && SEMC8 < LB2C21 && MAC3 > LBC8)
			{
				return Trigger{4.9698, 4.9698, nullptr, nullptr, true};
			}
            else if (SEMC21 > LBC21)
            {
				if(SEMC13 > LBC13)
				{
					if(SEMC1 < MAC1)
					{
						return Trigger{4.9697, 4.9697, StartRule_4_9697, nullptr, true}; 
					}
					else if(SEMC1 > MAC1 && SEMC1 < UBC1 && C1_SEMTrend != -0.1 && (MAL3 < MAC1 || MAL2 < MAC1 || MAL1 < MAC1) )
					{
						return Trigger{4.9696, 4.9696, StartRule_4_9696, nullptr, true}; 
					}
					else 
					{
						return Trigger{4.9616, 0, nullptr, nullptr, true}; 
					}
				}
				else if(SEMC1 > MAC1 && SEMC1 < UBC1 && C1_SEMTrend != -0.1 && MAC1 > LBC3)
				{
					if(MAL2 > MAC1 && MAL1 > MAC1 && MAL3 > MAC1)
					{
						return Trigger{4.9695, 4.9695, StartRule_4_9695, nullptr, true}; 
					}
					else 
					{
						return Trigger{4.9615, 0, nullptr, nullptr, true};
					}
				}
				else if(MAC1 >= LBC5)
				{
					if(MAL2 < MAC1 && MAL1 < MAC1 && SEMC1 < MAC1)
					{
						return Trigger{4.9694, 4.9694, nullptr, nullptr, true};
					}
					else if(SEMC1 > UBC1)
					{
						return Trigger{4.9645, -4.9645, nullptr, nullptr, true};
					}
					else 
					{
						return Trigger{4.9614, 0, nullptr, nullptr, true};
					}
				}
				else if(MAC1 < LBC3)
				{
					if(SEML1 > LBC1 && SEML2 > LBC1)
					{
						return Trigger{4.9644, -4.9644, nullptr, nullptr, true}; 
					}
					else 
					{
						return Trigger{4.9693, 4.9693, StartRule_4_9693, nullptr, true};  
					}
				}
				else if(MAC1 < LBC5 && (SEMC1 < LBC1 || SEMC1 > UBC1) )
				{
					return Trigger{4.9643, -4.9643, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.9613, 0, nullptr, nullptr, true};
				}
            }
            else if (SEMC13 > LBC13)
            {
                return Trigger{4.9612, 0, nullptr, nullptr, true}; 
            }
            else if (SEMC13 < MAC3)
			{
				if(SEMC1 < MAC1 && SEML1 < MAL1 && (SEML2 < MAL2 || MAL3 < MAL2 || MAL3 < MAL1 || SEML2 < MAC1) )
				{
					return Trigger{4.9692, 4.9692, StartRule_4_9692, nullptr, true}; 
				}
				else if(SEMC1 > MAC1 && (MAL1 > MAC2 || MAL2 > MAC2 || MAL3 > MAC2) 
				&& MAL1 > MAC1 && MAL2 > MAC1 && MAL3 > MAC1 && (SEMC1 < UBC1 || MAL3 < UBC1))
				{
					return Trigger{4.9691, 4.9691, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.9611, 0, nullptr, nullptr, true}; 
				}
			}
            else if (SEMC13 < LBC8) 
            {
                return Trigger{4.9642, -4.9642, StartRule_4_9642, StopRule_4_9642, true}; 
            }
            else if (SEMC13 < LBC13)
            {
                if (MAC2 < LB2C13)
                {
                    return Trigger{4.9688, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 < MAC1 && SEMC5 > LBC1 && SEMC8 < MAC1 && SEMC8 > LBC1 && SEMC3 < SEMC5 && SEMC4 < SEMC5 && SEMC1 < UBC1)
                {
                    return Trigger{4.9687, 0, nullptr, nullptr, true};
                }
                else if (SEMC13 > MAC3 && SEMC21 > MAC3)
                {
                    if ((MAC1 > LB2C13 || MAC1 > LB2C21) && MAL2 > MAC1 && SEMC1 > MAC1 && SEMC13 > SEMC21)
                    {
                        return Trigger{4.9609, 0, nullptr, nullptr, true};
                    }
                    else if (MAC1 < LB2C13 && MAC1 < LB2C21)
                    {
						if(MAC1 < LBC3)
						{
							return Trigger{4.9639, -4.9639, nullptr, nullptr, true};
						}
						else 
						{
							return Trigger{4.9608, 0, nullptr, nullptr, true};
						}
                    }
                    else if (MAL2 < MAL1 || MAL2 < MAC1 || MAL2 < SEMC2)
                    {
						if(MAC1 < LBC5)
                    {
							return Trigger{4.9638, -4.9638, nullptr, nullptr, true};
                    }
						else if(MAL2 > SEMC5)
						{
							return Trigger{4.9683, 4.9683, nullptr, nullptr, true};
                }
                else
                {
							return Trigger{4.9607, 0, nullptr, nullptr, true};
                }
            }
                    else if(SEMC3 > minimum(LB2C13, LB2C21) && SEMC2 > minimum(LB2C13, LB2C21))
                {
                        return Trigger{4.9686, 0, nullptr, nullptr, true};
                }
                else
                {
                        return Trigger{4.9606, 0, nullptr, nullptr, true};
                }
            }
                else
            {
                    return Trigger{4.9605, 0, nullptr, nullptr, true};
            }
            }
            else
            {
                return Trigger{4.9604, 0, nullptr, nullptr, true};
            }
            
            
                
                
                    
                
                
                
                    
                
            
        }

        if (basicTrigger == 4.94)
        {
            if (cParam.C2_LLB2_stop == -1)
            {
                return Trigger{4.9449, -4.9449, StartRule_4_9449, nullptr, true};
            }
            else if (SEMC3 < LB2C5)
            {
                return Trigger{4.9499, 4.9499, nullptr, nullptr, true};
            }
            else if (C3_C5_LLB2_Cont_MAC == 1)
            {
                if (MAC2 < LBC5)
                {
                    if (SEMC1 < MAC1 || SEMC3 > SEMC5)
                    {
                        return Trigger{4.9498, 4.9498, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.9446, -4.9446, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.9497, 4.9497, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > SEMC2 && SEMC1 < MAC1)
            {
                return Trigger{4.9496, 4.9496, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC5 && SEMC1 > MAC1 && MAL2 < SEMC1)
            {
                return Trigger{4.9448, -4.9448, nullptr, nullptr, true};
            }
            else if (MAL2 < LBC5 && MAC2 < LBC5 && SEMC1 > MAC1 && MAL2 < SEMC1)
            {
                return Trigger{4.9447, -4.9447, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.9419, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.93)
        {
            if (SEMC4 > SEMC5)
            {
                return Trigger{4.9349, -4.9349, nullptr, nullptr, true};
            }
            else if (MAL3 < SEMC4 && MAL2 < SEMC4 && MAL1 < SEMC4)
            {
                return Trigger{4.9348, -4.9348, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.9399, 4.9399, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.92)
        {
            if (MAL2 > SEMC1 && MAL2 > SEMC2 && MAL2 > SEMC3)
            {
                return Trigger{4.9299, 4.9299, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC1 && SEMC1 > MAC1 && MAL3 < MAL2 && MAL3 < MAL1)
            {
                return Trigger{4.9249, -4.9249, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.9219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.91)
        {
            if (MAC2 < LBC5)
            {
                if (SEMC1 < MAC1 || SEMC3 > SEMC5)
                {
                    return Trigger{4.9199, 4.9199, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.9149, -4.9149, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < MAC1 || SEMC3 > SEMC5 || SEMC1 > SEMC2 || SEMC1 > SEMC3)
            {
                return Trigger{4.9198, 4.9198, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.9119, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.88)
        {
            if (SEMC3 > MAC1)
            {
                return Trigger{4.8849, -4.8849, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC1 && MAL1 > MAC1)
            {
                if (UBC1 > SEMC4 && MAL2 > MAL1 && MAL2 < SEMC1 && SEMC3 > LB2C5 && MAL3 < UBC1 && (SEML1 < UBC1 || SEMC1 < UBC1))
                {
                    return Trigger{4.8899, 4.8899, StartRule_4_8899, nullptr, true};
                }
                else if (UBC1 < SEMC4 && MAL3 < UBC1 && SEMC1 < UBC1)
                {
                    return Trigger{4.8898, 4.8898, StartRule_4_8898, StopRule_4_8898, true};
                }
                else
                {
                    return Trigger{4.8848, -4.8848, nullptr, nullptr, true};
                }
            }
            else if (MAL1 > MAC1)
            {
                return Trigger{4.8819, 0, nullptr, nullptr, true};
            }
            else if (UBC1 < SEMC4 && MAL3 < UBC1 && SEMC1 < UBC1)
            {
                return Trigger{4.8897, 4.8897, StartRule_4_8897, nullptr, true};
            }
            else if (MAL2 < SEMC4)
            {
                return Trigger{4.8847, -4.8847, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.8818, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.87)
        {
            if (MAL2 < SEMC2)
            {
                return Trigger{4.8749, -4.8749, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.8719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.86) { 
			
				
			
            if (LB2C3 < LB2C5 && LB2C5 < LB2C8 && LB2C8 < LB2C13 && LB2C13 < LB2C21)
            {
                return Trigger{4.8699, 4.8699, nullptr, nullptr, true};
            }
            else if (SEMC3 > LBC3 && SEMC2 < LB2C4)
            {
                return Trigger{4.8695, 4.8695, nullptr, nullptr, true};
            }
            else if (SEMC3 <= minimum(LB2C13, LB2C21))
            {
                return Trigger{4.8619, 4.8619, nullptr, nullptr, true};
            }
            else if (LB2C3 > LB2C5)
            {
                if (MAC2 > MAC5 && MAC3 > MAC5 && MAC1 > LBC5 && MAL1 > LBC5 && LBC2 > LBC5)
                {
                    return Trigger{4.8698, 4.8698, StartRule_4_8698, nullptr, true};
                }
                else if (MAC3 < LBC13 && MAC3 < LBC21)
                {
                    return Trigger{4.8697, 4.8697, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8649, -4.8649, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.8648, -4.8648, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.85)
        {
            if (C3_C5_LLB2_Cont_MAC == 1)
            {
                return Trigger{4.8599, 4.8599, nullptr, nullptr, true};
            }
            else if (LB2C2 < LB2C3 && LB2C2 < LB2C4 && LB2C2 < LB2C5 && LB2C2 < LB2C8 && LB2C2 < LB2C13 && SEMC2 < SEMC3 && SEMC2 < SEMC4)
            {
                return Trigger{4.8598, 4.8598, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == 1)
            {
                if (MAC1 > MAC3 && MAC3 > MAC5 && C3_UBLB1_Dir == 1 && C4_UBLB1_Dir == 1 && SEMC3 < UBC3 && SEMC3 > MAC3 && MAL2 > MAC5)
                {
                    return Trigger{4.8597, 4.8597, nullptr, nullptr, true};
                }
                else if (SEMC5 < MAC5 && SEMC4 < MAC4)
                {
                    if (SEMC3 < SEMC4 || SEMC3 < SEMC5)
                    {
                        return Trigger{4.8549, -4.8549, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.8519, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < MAC3)
                {
                    if (MAC2 > MAC3)
                    {
                        return Trigger{4.8596, 4.8596, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC3)
                    {
                        return Trigger{4.8548, -4.8548, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.8518, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC1 > MAC3 && MAC3 > MAC5 && (C3_UBLB1_Dir == 1 || C4_UBLB1_Dir == 1) && SEMC3 < UBC3 && SEMC3 > MAC3 && SEMC2 < MAC3 && SEMC1 < LB2C2 && MAL2 > MAC4)
                {
                    return Trigger{4.8595, 4.8595, nullptr, nullptr, true};
                }
                else if (LB2C2 > LB2C3 && MAL2 < LBC2 && MAL2 < SEMC2)
                {
                    return Trigger{4.8547, -4.8547, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8517, 0, nullptr, nullptr, true};
                }
            }
            else if (LB2C2 > LB2C3 && MAL2 < LBC2 && MAL2 < SEMC2)
            {
                return Trigger{4.8546, -4.8546, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == -1)
            {
                return Trigger{4.8516, 0, nullptr, nullptr, true};
            }
            else if ((C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == -1) || (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == 1))
            {
                if (MAL2 < LBC2 && MAL2 < SEMC2 && SEMC2 < SEMC3)
                {
                    return Trigger{4.8545, -4.8545, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8515, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.84)
        {
            if (SEMC5 <= LBC5 && UBC1 <= LBC5)
            {
                if (MAL1 < SEMC4 && MAL2 < SEMC4 && MAL1 > SEMC3 && MAL2 > SEMC3 && SEMC4 > LBC2)
                {
                    return Trigger{4.8499, 4.8499, nullptr, nullptr, true};
                }
                else if ((C5_C21_Flag_Trend_Lower == 1 || C3_C13_Flag_Trend_Lower == 1) && ((MAL2 < SEMC4 && UBC1 > SEMC4) || MAC1 < LBC8 || (MAL2 < minimum(SEMC5, MAC1) && MAL2 < MAL1 && SEMC4 < MAC1)) && SEMC3 > minimum(LB2C13, LB2C21))
                {
                    return Trigger{4.8449, -4.8449, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8419, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                if (MAL1 > SEMC3 && MAL2 > SEMC3)
                {
                    return Trigger{4.8498, 4.8498, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8418, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.83)
        {
            if (SEMC2 < LB2C4)
            {
                if (SEMC2 < MAC1 && SEMC3 < MAC1 && SEMC4 < MAC1 && SEMC5 < MAC1)
                {
                    return Trigger{4.8399, 4.8399, nullptr, StopRule_4_8399, true};
                }
                else if (MAL3 > MAL2 && MAL2 > MAL1)
                {
                    return Trigger{4.8398, 4.8398, nullptr, StopRule_4_8398, true};
                }
                else if (SEMC1 < LB2C4)
                {
                    return Trigger{4.8397, 4.8397, nullptr, StopRule_4_8397, true};
                }
                else if ((C5_C21_Flag_Trend_Lower == 1 || C3_C13_Flag_Trend_Lower == 1) && ((MAL2 < SEMC4 && UBC1 > SEMC4) || MAC1 < LBC8 || (MAL2 < minimum(SEMC5, MAC1) && MAL2 < MAL1 && SEMC4 < MAC1)) && SEMC3 > minimum(LB2C13, LB2C21))
                {
                    return Trigger{4.8349, -4.8349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8319, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC4 > LBC8 || MAL2 > LBC8 || MAC1 > LBC8)
            {
                return Trigger{4.8396, 4.8396, nullptr, StopRule_4_8396, true};
            }
            else
            {
                return Trigger{4.8348, -4.8348, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.82)
        {
            if (LB2C4 <= LB2C5)
            {
                if (MAC1 > LBC8 && SEMC3 > LBC8)
                {
                    return Trigger{4.8299, 4.8299, nullptr, StopRule_4_8299, true};
                }
                else if (MAC1 > LBC4 || SEML3 > LBC3)
                {
                    return Trigger{4.8249, -4.8249, nullptr, nullptr, true};
                }
                else if (SEMC2 < LB2C3)
                {
                    return Trigger{4.8248, -4.8248, nullptr, nullptr, true};
                }
                else if (MAL3 < LBC1)
                {
                    return Trigger{4.8247, -4.8247, nullptr, nullptr, true};
                }
                else if (SEMC4 > LBC4)
                {
                    return Trigger{4.8246, -4.8246, nullptr, nullptr, true};
                }
                else if (MAL3 < LB2C3)
                {
                    return Trigger{4.8296, 4.8296, StartRule_4_8296, StopRule_4_8296, true};
                }
                else
                {
                    return Trigger{4.8298, 4.8298, nullptr, StopRule_4_8298, true};
                }
            }
            else if (LB2C4 > LB2C5)
            {
                if (MAL2 > LBC8)
                {
                    return Trigger{4.8297, 4.8297, nullptr, StopRule_4_8297, true};
                }
                else if (MAC1 > LBC4 || SEML3 > LBC3 || SEMC2 < LB2C3 || MAL3 < LBC1 || SEMC4 > LBC4 || (MAL1 < LB2C4 && MAL2 < LB2C4 && MAL3 < LB2C4))
                {
                    return Trigger{4.8245, -4.8245, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.8219, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.78)
        {
            if (MAC2 > LBC13 && MAC1 > LB2C13 && MAL1 > LB2C21 && SEMC3 < LBC2)
            {
                return Trigger{4.7899, 4.7899, nullptr, nullptr, true};
            }
            else if ((MAC2 < LBC13 || MAC1 < LB2C13 || MAL1 < LB2C21) && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 > LB2C3)
            {
                if (SEMC3 < LBC2)
                {
                    return Trigger{4.7849, -4.7849, StartRule_4_7849, nullptr, true};
                }
                else
                {
                    return Trigger{4.7848, -4.7848, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 < LBC2)
            {
                return Trigger{4.7847, -4.7847, nullptr, nullptr, true};
            }
            else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 > LB2C3)
            {
                return Trigger{4.7846, -4.7846, nullptr, nullptr, true};
            }
            else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 < LB2C3)
            {
                return Trigger{4.7845, -4.7845, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.7819, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.77) {
			
					
       
			
            
                
            
			
            
                
            
			
            
                
            
			
            
                
            
			
            
                
            
			
            
                
            
			
            
                
            
			if (SEMC8 < LBC8)
        {
                return Trigger{4.7769, 4.7769, nullptr, nullptr, true};
            }
			else if (MAC2 > LBC13 && MAC1 > LB2C13 && MAL1 > LB2C21 && MAL2 < LB2C4 && SEMC3 < LBC3)
            {
                return Trigger{4.7799, 4.7799, nullptr, nullptr, true};
            }
            else if (MAC2 < LBC13 || MAC1 < LB2C13 || MAL1 < LB2C21)
            {
                if (SEMC3 < LBC2)
                {
                    return Trigger{4.7749, -4.7749, StartRule_4_7749, nullptr, true};
                }
                else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 > LB2C3)
                {
					if(MAL2 < LB2C13 && MAL2 < LB2C21)
                {
                    return Trigger{4.7748, -4.7748, nullptr, nullptr, true};
                }
					else 
					{
						return Trigger{4.7779, 4.7779, nullptr, nullptr, true};
					}
                }
                else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 < LB2C3)
                {
					if(MAL2 < LB2C13 && MAL2 < LB2C21 && MAL1 > LB2C8)
                {
                    return Trigger{4.7747, -4.7747, nullptr, nullptr, true};
                }
                else
                {
						return Trigger{4.7778, 4.7778, nullptr, nullptr, true};
					}
                }
                else
                {
                    return Trigger{4.7719, 4.7719, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 > LB2C3)
            {
                return Trigger{4.7718, 4.7718, nullptr, nullptr, true};
            }
            else if (SEMC3 > LBC2 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 < LB2C3)
            {
				if(SEMC5 > LBC5 && SEMC5 > MAC21)
            {
                return Trigger{4.7746, -4.7746, nullptr, nullptr, true};
            }
				else 
            {
					return Trigger{4.7717, 4.7717, nullptr, nullptr, true};
				}
            }
            else
            {
                return Trigger{4.7716, 4.7716, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.76)
        {
            return Trigger{4.7699, 4.7699, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.75)
        {
            return Trigger{4.7599, 4.7599, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.74)
        {
            if (MAC1 > MAC3)
            {
                if (SEMC3 > MAC3 && MAL2 > SEMC3 && MAL3 > SEMC3 && SEMC1 > SEMC3 && SEMC2 > SEMC3)
                {
                    return Trigger{4.7499, 4.7499, nullptr, nullptr, true};
                }
                else if (SEMC3 < MAC3 && MAL2 < SEMC2 && SEMC2 > MAC2)
                {
                    return Trigger{4.7449, -4.7449, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7419, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > MAC2)
            {
                if (SEMC5 < MAC5 && MAL2 < MAC1 && SEMC1 < MAC1 && MAL2 < SEMC2 && C2_SEMShortTrend != 1 && MAL3 < SEMC1 && MAL3 < LBC1 && SEMC2 < MAC2)
                {
                    return Trigger{4.7448, -4.7448, nullptr, nullptr, true};
                }
                else if (cParam.C5SEM_LB2C13C21_conf == 0)
                {
                    if (MAL3 > SEMC2 && (MAL2 > MAC1 || SEMC1 > MAC1))
                    {
                        return Trigger{4.7498, 4.7498, nullptr, nullptr, true};
                    }
                    else if (MAL3 < SEMC2 && MAL2 < SEMC1)
                    {
                        return Trigger{4.7447, -4.7447, StartRule_4_7447, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.7418, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 > MAC2 && (MAL2 > SEMC2 || MAL2 < MAC1 || (SEMC1 < MAC1 && MAL2 > SEMC1)))
                {
                    return Trigger{4.7497, 4.7497, nullptr, nullptr, true};
                }
                else if (C3_C5_LLB2_Cont_MAC == 1)
                {
                    if (SEMC2 > MAC2)
                    {
                        return Trigger{4.7495, 4.7495, nullptr, nullptr, true};
                    }
                    else if (SEMC2 < MAC2 && SEMC1 > MAC1 && MAL2 < SEMC1 && MAL3 < SEMC1 && MAL3 < MAL2)
                    {
                        return WithSideCandidates(
                            Trigger{4.7446, 4.7446, StartRule_4_7446_Positive, StopRule_4_7446, true},
                            Trigger{4.7446, -4.7446, StartRule_4_7446_Negative, nullptr, true});
                    }
                    else
                    {
                        return Trigger{4.7417, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 > MAC2 && MAL2 < SEMC2 && MAL3 < SEMC2 && MAL2 > MAC1 && SEMC1 > MAC1)
                {
                    return Trigger{4.7445, -4.7445, nullptr, nullptr, true};
                }
                else if (SEMC2 < MAC2 && MAL3 < MAL2)
                {
                    return Trigger{4.7444, -4.7444, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7416, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.73)
        {
            if (MAC2 > MAC3)
            {
                if (SEMC1 < MAC1 && SEMC2 < MAC2)
                {
                    return Trigger{4.7399, 4.7399, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7349, -4.7349, nullptr, nullptr, true};
                }
            }
            else if (MAC1 >= MAC2 && SEMC2 > MAC2)
            {
                if (SEMC1 < MAC1)
                {
                    return Trigger{4.7398, 4.7398, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7348, -4.7348, nullptr, nullptr, true};
                }
            }
            else if (MAC1 < MAC2 && MAC2 < MAC3)
            {
                if (SEMC2 < MAC2 && MAL3 < MAL2 && (MAL2 > SEMC2 || MAL3 > SEMC2))
                {
                    return Trigger{4.7397, 4.7397, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7347, -4.7347, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.7319, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.72)
        {
            if (MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC4 && MAL2 > SEMC5 && MAL2 > MAC1 && MAL2 > MAC2 && MAL2 > MAC3 && MAL2 > MAC5 && SEMC13 > SEMC21 && SEMC8 > SEMC21 && SEMC5 > SEMC21 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC2 > SEMC3)
            {
                return Trigger{4.7299, 4.7299, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC8 && SEMC5 < MAC5 && MAL2 > SEMC5 && MAC1 < MAC5)
            {
                return Trigger{4.7298, 4.7298, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC21 && MAC5 > SEMC21 && SEMC21 > MAC21 && SEMC1 < MAC1 && SEMC5 < UBC1 && MAC1 > LBC5 && SEMC8 > SEMC21 && SEMC13 > SEMC21 && (C5_UBLB1_Dir == 1 || (MAC1 > MAC2 && MAC1 > MAC3 && MAC1 > MAC5)))
            {
                return Trigger{4.7297, 4.7297, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC8 && SEMC5 > MAC5 && SEMC2 > SEMC3 && SEMC3 > SEMC4 && MAL2 > SEMC5 && MAL2 < MAL1 && MAL2 < LBC89)
            {
                return Trigger{4.7296, 4.7296, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == 1)
            {
                if (UBC1 < MAC2 && SEMC5 < MAC1)
                {
                    return Trigger{4.7249, -4.7249, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC1 && SEMC1 < MAC1)
                {
                    return Trigger{4.7248, -4.7248, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7247, -4.7247, StartRule_4_7247, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == -1)
            {
                if (UBC1 < MAC2 && SEMC5 < MAC1)
                {
                    return Trigger{4.7219, 0, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC1 && SEMC1 < MAC1)
                {
                    return Trigger{4.7246, -4.7246, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7245, -4.7245, nullptr, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == 1)
            {
                return Trigger{4.7244, -4.7244, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == -1)
            {
                if (SEMC5 < MAC1 && (SEMC13 > SEMC89 || SEMC21 > SEMC89 || SEMC8 > SEMC89))
                {
                    return Trigger{4.7295, 4.7295, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.7243, -4.7243, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.71) { 
		
				


            if (MAL2 < LB2C5)
            {
				if(SEMC8 < LBC8 && SEMC5 < LBC5 && SEMC4 < MAC1)
				{
					return Trigger{4.7187, 4.7187, nullptr, nullptr, true};
				}
				else if(SEMC8 > LBC8 && SEMC4 > MAC1)
				{
					return Trigger{4.7142, -4.7142, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.7107, 0, nullptr, nullptr, true};
				}
            }
            else if (SEMC5 < LB2C8)
            {
				if(SEMC8 < LB2C21)
                {
					if(SEMC5 <= MAC1)
					{
						return Trigger{4.7199, 4.7199, nullptr, nullptr, true};
                }
					else if(SEMC5 > MAC1 && MAL2 < SEMC5 && MAL2 < MAC1)
                {
						return Trigger{4.7149, -4.7149, nullptr, nullptr, true};
					}
					else 
                    {
						return Trigger{4.7119, 0, nullptr, nullptr, true};
					}
                    }
				else if(SEMC8 > LB2C21 && SEMC5 > MAC1)
				{
					if(MAL2 < SEMC5 && MAL2 < MAC1)
                    {
                        return Trigger{4.7148, -4.7148, nullptr, nullptr, true};
                    }
                    else
                    {
						return Trigger{4.7118, 0, nullptr, nullptr, true};
                    }
                }
				else if(SEMC5 < MAC1 && SEMC4 < MAC1) 
                {
					if(SEMC21 > MAC21)
                    {
						if(MAL2 >= MAC1)
						{
							return Trigger{4.7198, 4.7198, nullptr, nullptr, true};
                    }
						else if(MAL2 < MAC1 && SEMC1 > LBC1)
                    {
                        return Trigger{4.7147, -4.7147, nullptr, nullptr, true};
                    }
                    else
                    {
							return Trigger{4.7117, 0, nullptr, nullptr, true};
                }
            }
					else if(SEMC1 < LB2C5 || SEMC2 < LB2C5 || SEMC3 < LB2C5)
					{
						return Trigger{4.7197, 4.7197, nullptr, nullptr, true};
					}
					else 
					{
						return Trigger{4.7116, 0, nullptr, nullptr, true};
					}
				}
				else 
				{
					return Trigger{4.7115, 0, nullptr, nullptr, true};
				}
            }
            else if (SEMC2 < LB2C4 && SEMC1 > MAC1 && UBC1 < SEMC5)
            {
                return Trigger{4.7196, 4.7196, StartRule_4_7196, nullptr, true};
            }
            else if (SEMC8 < LB2C13 && SEMC8 < LB2C21 && MAC3 > LBC8)
            {
                return Trigger{4.7195, 4.7195, nullptr, nullptr, true};
            }
            else if (SEMC8 < LB2C13 && SEMC8 < LB2C21 )
            {
				if(MAL2 >= MAC1)
				{
					return Trigger{4.7194, 4.7194, nullptr, nullptr, true};
				}
				else if(MAL2 < MAC1)
				{
					if(SEMC1 > LBC1 || SEMC8 < LBC3 || (MAL3 > MAL2 && MAL2 > MAL1) )
					{
						return Trigger{4.7193, 4.7193, nullptr, nullptr, true};
					}
					else 
					{
						return Trigger{4.7114, 0, nullptr, nullptr, true}; 
					}
				}
            }
            else if (SEMC13 < LBC8 && MAC3 < LBC8)
            {
				if(SEMC8 <= LBC3 && SEMC5 < MAC1 && SEMC1 < MAC1 && MAL2 < MAC1)
				{
					return Trigger{4.7192, 4.7192, nullptr, nullptr, true};
				}
				else if(SEMC8 > LBC3 && (MAL1 < MAC1 || MAL2 < MAC1 || MAL3 < MAC1) 
				&& MAL2 < SEMC8 && MAL2 < LBC3) 
				{
					return Trigger{4.7146, -4.7146, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.7113, 0, nullptr, nullptr, true}; 
				}
            }
			else if (MAC5 < LBC13 && MAC5 < LBC21)
			{
				if(SEMC8 < LBC3)
				{
					return Trigger{4.7191, 4.7191, StartRule_4_7191, nullptr, true};
				}
				else 
				{
					return Trigger{4.7112, 0, nullptr, nullptr, true};
				}
			}
            else if (UB2C1 < LBC4)
            {
				if(SEMC3 < LB2C5 && SEMC2 < SEMC3 && MAL1 < SEMC4 && MAL2 < SEMC4 && MAL3 < SEMC4
				&& SEMC3 < SEMC4 && SEMC4 < SEMC5)
				{
					return Trigger{4.7145, -4.7145, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.7111, 0, nullptr, nullptr, true}; 
				}
            }
            else if (SEMC21 < LBC13)
			{
				if(SEMC8 < SEMC13 && SEMC13 < SEMC21)
				{
					if(MAL2 < MAC2 && SEMC1 < MAC1)
					{
						return Trigger{4.7189, 4.7189, nullptr, nullptr, true};
					}
					else
					{
						return Trigger{4.7109, 0, nullptr, nullptr, true};
					}
				}
				else 
				{
					return Trigger{4.7144, -4.7144, nullptr, nullptr, true};
				}
			}
            else if (SEMC13 < MAC3)
            {
				if(SEMC5 < MAC1)
				{
					return Trigger{4.7188, 4.7188, nullptr, nullptr, true};
				}
 				else if(MAL2 < SEMC4 && MAL2 < MAC1 && MAL2 < LBC3)
				{
					return Trigger{4.7143, -4.7143, nullptr, nullptr, true};
				}
 				else 
				{
					return Trigger{4.7108, 0, nullptr, nullptr, true};
				}
            }
            else if (SEMC21 > LBC21)
            {
				if(SEMC21 > MAC21)
				{
					if(SEMC1 < MAC1 && SEML1 < MAL1 && SEML2 < MAL2 && MAL3 < MAL2 && MAL2 < MAC1 && MAL1 < MAC1)
					{
						return Trigger{4.7186, 4.7186, nullptr, nullptr, true};
					}
					else 
					{
						return Trigger{4.7106, 0, nullptr, nullptr, true};
					}
				}
				else if(SEMC8 < LBC5 && SEMC4 < MAC1 && SEMC1 < MAC1 && MAL2 < MAC1
				&& SEMC3 < SEMC4 && SEMC4 < SEMC5)
				{
					return Trigger{4.7185, 4.7185, nullptr, nullptr, true};
				}
				else if(MAL1 > MAC1 || MAL2 > MAC1 || MAL3 > MAC1 || SEMC1 > MAC1)
				{
					return Trigger{4.7141, -4.7141, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.7105, 0, nullptr, nullptr, true};
				}
            }
			else
			{
				return Trigger{4.7104, 0, nullptr, nullptr, true};
			}
        }



        if (basicTrigger == 4.69)
        {
            if (SEMC13 < LBC8)
            {
                if (MAL2 < SEMC2)
                {
                    return Trigger{4.6949, -4.6949, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6948, -4.6948, StartRule_4_6948, nullptr, true};
                }
            }
            else if (MAL2 > SEMC5 && SEMC3 > SEMC5)
            {
                return Trigger{4.6999, 4.6999, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.6919, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.68)
        {
            if (SEMC5 >= LBC1)
            {
                if (MAL2 > SEMC5 && SEML2 > SEMC5 && SEMC1 > MAC1)
                {
                    return Trigger{4.6899, 4.6899, nullptr, nullptr, true};
                }
                else if (MAL2 > SEMC5 && SEML2 > SEMC5 && SEMC1 < MAC1)
                {
                    return Trigger{4.6895, 4.6895, nullptr, StopRule_4_6895, true};
                }
                else if (MAL2 < SEMC5 && SEML2 < SEMC5 && MAL2 < MAC1 && SEMC1 < MAC1)
                {
                    return Trigger{4.6847, -4.6847, nullptr, nullptr, true};
                }
                else if ((MAL2 < SEMC5 || SEML2 < SEMC5) && MAL2 < MAC1 && SEMC1 < MAC1)
                {
                    return Trigger{4.6846, -4.6846, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6819, 0, nullptr, nullptr, true};
                }
            }

            if (SEMC5 < LBC1)
            {
                if (SEMC5 < LB2C8 && SEMC1 < MAC1 && SEMC1 > SEMC5 && MAL2 > SEMC5 && SEML2 > SEMC5 && MAL2 > SEMC2)
                {
                    return Trigger{4.6898, 4.6898, nullptr, nullptr, true};
                }
                else if (SEMC5 < LB2C8 && SEMC1 < MAC1 && SEMC1 > SEMC5 && MAL2 > SEMC5 && SEML2 > SEMC5 && MAL2 < SEMC2)
                {
                    return WithSideCandidates(
                        Trigger{4.6897, 4.6897, nullptr, StopRule_4_6897, true},
                        Trigger{4.6897, -4.6897, StartRule_4_6897_Negative, nullptr, false});
                }
                else if (MAL2 > MAC1 && MAL2 > MAL1 && SEMC1 > MAC1 && SEMC1 < UBC1 && SEML2 < MAL2 && SEML1 < MAL2)
                {
                    return Trigger{4.6896, 4.6896, nullptr, nullptr, true};
                }
                else if (MAL1 < MAC1 && MAL2 < MAC1 && MAL3 < MAC1 && MAL2 < MAL1 && SEMC5 > LB2C8)
                {
                    return Trigger{4.6848, -4.6848, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC1 || MAL2 < SEMC2 || (MAL2 < MAL3 && MAL3 > MAC1 && SEMC1 > MAC1) || (MAL2 < MAL1 && MAL2 < MAC1) || MAL2 < LBC2)
                {
                    return Trigger{4.6849, -4.6849, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6818, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.67)
        {
            if (SEMC5 < LB2C8 && SEMC1 < MAC1 && SEMC1 > SEMC5)
            {
                return Trigger{4.6799, 4.6799, nullptr, nullptr, true};
            }
            else if (SEMC5 >= LBC1 && SEMC5 < MAC1 && SEMC1 < UBC1 && MAC2 < LBC5 && SEMC8 < MAC2 && SEMC2 > SEMC5 && SEMC2 > SEMC3 && SEMC2 < MAC2)
            {
                return Trigger{4.6798, 4.6798, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC1 || MAL2 < SEMC2 || (MAL2 < MAL3 && MAL3 > MAC1))
            {
                return Trigger{4.6749, -4.6749, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.6719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.65)
        {
            if ((SEMC13 < LB2C89 || MAC5 < LB2C89))
            {
                if (SEMC5 > maximum(SEMC21, SEMC13) || SEMC5 > SEMC21 || SEMC13 > SEMC21)
                {
                    return Trigger{4.6599, 4.6599, nullptr, nullptr, true};
                }
                else if (SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC5 > SEMC8 && (SEMC3 > MAC3 || SEMC2 > MAC2))
                {
                    return Trigger{4.6598, 4.6598, StartRule_4_6598, nullptr, true};
                }
                else if (SEMC21 < LBC21 && SEMC5 < SEMC21 && SEMC13 < SEMC21 && SEMC8 < SEMC21 && MAL2 < maximum(SEMC21, SEMC13) && MAC2 < MAC3)
                {
                    return Trigger{4.6549, -4.6549, nullptr, nullptr, true};
                }
                else if (SEMC21 > LBC21 && SEMC5 < SEMC21 && SEMC13 < SEMC21 && SEMC8 < SEMC21 && MAL2 < SEMC13 && MAC2 < MAC3)
                {
                    return Trigger{4.6548, -4.6548, nullptr, nullptr, true};
                }
                else if (SEMC21 > LBC21 && SEMC5 < SEMC13 && SEMC5 < SEMC8 && SEMC13 < SEMC21 && SEMC8 < SEMC13 && MAL2 < SEMC2 && MAC2 < MAC3)
                {
                    return Trigger{4.6547, -4.6547, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6519, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC89 < LBC89)
            {
                return Trigger{4.6596, 0, nullptr, nullptr, true};
            }
            else if (MAC5 < LBC89)
            {
                if (MAC2 > MAC3)
                {
                    return Trigger{4.6595, 4.6595, StartRule_4_6595, nullptr, true};
                }
                else if (SEMC21 < MAC5)
                {
                    return Trigger{4.6594, 4.6594, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6518, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC5 < MAC89)
            {
                if (MAC2 > MAC3)
                {
                    return Trigger{4.6593, 4.6593, StartRule_4_6593, nullptr, true};
                }
                else if (SEMC5 > SEMC13 && SEMC4 > SEMC13 && SEMC4 > SEMC5 && SEMC1 < MAC1 && SEMC2 > SEMC5)
                {
                    return Trigger{4.6592, 4.6592, StartRule_4_6592, nullptr, true};
                }
                else if (SEMC5 > SEMC8 && MAL2 > MAL1 && SEMC1 < MAC1)
                {
                    return Trigger{4.6591, 4.6591, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.6546, -4.6546, nullptr, nullptr, true};
                }
            }
            else if (SEMC21 < MAC5 && MAC1 < LBC5)
            {
                return Trigger{4.6589, 4.6589, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.6545, -4.6545, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.62)
        {
            if (MAL2 <= MAC5)
            {
                if (MAL2 >= MAC1)
                {
                    return Trigger{4.6299, 4.6299, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC1)
                {
                    return Trigger{4.6298, 4.6298, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > MAC5)
            {
                return Trigger{4.6219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.59)
        {
            if (SEMC89 < LBC89)
            {
                return Trigger{4.5999, 0, nullptr, nullptr, true};
            }
            else if (MAC5 > LBC21 && SEMC5 > MAC5 && C5_SEMTrend != -0.1 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC21 < LBC21)
            {
                return Trigger{4.5998, 4.5998, StartRule_4_5998, nullptr, true};
            }
            else if (SEMC5 > MAC5 && C5_SEMTrend != -0.1 && MAC5 < LBC21 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC1 > MAC1 && SEMC1 > SEMC5 && SEMC1 > SEMC2 && SEMC1 > SEMC3 && SEMC1 > SEMC4 && SEMC21 < LBC21)
            {
                return Trigger{4.5997, 4.5997, nullptr, nullptr, true};
            }
            else if (MAC2 < MAC3 && MAC3 < MAC5 && MAC1 < MAC5 && SEMC5 < LBC5 && SEMC8 < LBC8 && SEMC13 < LBC13 && UBC1 < MAC2)
            {
                return Trigger{4.5996, 4.5996, nullptr, nullptr, true};
            }
            else if (SEMC8 < LBC8 && SEMC5 < LBC5 && SEMC3 < LBC3 && SEMC2 < LBC2 && MAL2 > MAC89)
            {
                return Trigger{4.5987, 4.5987, nullptr, nullptr, true};
            }
            else if (MAC2 > MAC3)
            {
                if (SEMC1 > MAC1 && MAL2 > MAC3 && ((MAL2 > MAL1 && MAL2 > MAC1) || (MAL2 > MAC1 && MAL2 < UBC2)) && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC4 > MAC4 && (SEMC2 > SEMC3 || SEMC3 > SEMC4) && SEMC2 > SEMC5 && (MAL2 > MAC2 || MAL2 > SEMC5) && (MAL2 > MAL1 || MAL2 > SEMC3 || MAL2 < UBC2))
                {
                    return Trigger{4.5995, 4.5995, StartRule_4_5995, nullptr, true};
                }
                else if (SEMC1 < MAC1 && MAL2 > MAC3 && SEMC2 > MAC2 && SEMC3 > MAC3 && (SEMC2 > SEMC3 || SEMC3 > SEMC4) && SEMC2 > SEMC5 && (MAL2 > MAC2 || MAL2 > SEMC5))
                {
                    return Trigger{4.5994, 4.5994, nullptr, nullptr, true};
                }
                else if (SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC5 < MAC5 && SEMC2 < SEMC3 && SEMC2 < SEMC5 && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC5 && SEMC2 < LBC2 && SEMC5 < LBC5 && SEMC8 < LBC5 && MAL2 < MAL1 && MAL3 < SEMC2 && UBC1 > SEMC5 && UBC1 > SEMC4 && UBC1 > SEMC3)
                {
                    return Trigger{4.5949, -4.5949, nullptr, nullptr, true};
                }
                else if (SEMC5 > SEMC21 || SEMC8 > SEMC21 || SEMC13 > SEMC21)
                {
                    if (MAL2 <= MAC3)
                    {
                        if (MAL1 > SEMC2 || MAL2 > SEMC2 || MAL3 > SEMC2)
                        {
                            return Trigger{4.5993, 4.5993, StartRule_4_5993, nullptr, true};
                        }
                        else if (MAL2 < SEMC2 && MAL3 < SEMC2 && MAL2 < MAL1 && MAL3 < MAL2 && SEMC2 < LBC2)
                        {
                            return Trigger{4.5948, -4.5948, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.5919, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 > MAC3)
                    {
                        if ((MAL2 < SEMC2 && MAL2 < SEMC1 && MAL2 < MAL1) || (MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC5 && MAL2 < MAC1))
                        {
                            return Trigger{4.5947, -4.5947, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.5918, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC1 > SEMC2 && SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5 && MAL2 > MAC1 && MAL2 > SEMC3)
                {
                    return Trigger{4.5992, 4.5992, nullptr, nullptr, true};
                }
                else if (SEMC2 < MAC2 && SEMC5 < MAC5 && (SEMC2 > SEMC5 || SEMC3 > SEMC5) && MAL2 > SEMC2 && MAL2 > SEMC5)
                {
                    return Trigger{4.5991, 4.5991, nullptr, nullptr, true};
                }
                else if (SEMC5 > MAC5 && MAC3 > MAC5 && MAC2 > MAC5 && MAL2 > SEMC1 && MAL2 > SEMC2)
                {
                    return Trigger{4.5989, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.5946, -4.5946, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > MAC1 && MAL2 > SEMC1)
            {
                return Trigger{4.5988, 0, nullptr, nullptr, true};
            }
            else if (MAC1 < MAC3 && (MAL2 < MAC1 || MAL2 < SEMC1))
            {
                return Trigger{4.5945, -4.5945, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.5917, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.57)
        {
            if (MAL3 < LBC1 && SEMC1 < LBC1)
            {
                return Trigger{4.5719, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 > MAC1)
            {
                return Trigger{4.5749, -4.5749, StartRule_4_5749, nullptr, true};
            }
            else
            {
                return Trigger{4.5799, 4.5799, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.56)
        {
            if (MAC2 > MAC3 && MAC3 > MAC5)
            {
                if (SEMC3 > MAC5)
                {
                    if (MAL2 < SEMC1)
                    {
                        return Trigger{4.5649, -4.5649, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.5648, -4.5648, StartRule_4_5648, nullptr, true};
                    }
                }
                else if (SEMC1 > MAC1)
                {
                    return Trigger{4.5699, 4.5699, StartRule_4_5699, nullptr, true};
                }
                else
                {
                    return Trigger{4.5698, 4.5698, StartRule_4_5698, nullptr, true};
                }
            }
            else if (MAC2 < MAC3)
            {
                return Trigger{4.5647, -4.5647, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.5619, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.54)
        {
            if (SEMC13 <= LB2C89)
            {
                if (SEMC1 < MAC1)
                {
                    return Trigger{4.5499, 4.5499, StartRule_4_5499, nullptr, true};
                }
                else if (SEMC13 > SEMC21)
                {
                    return Trigger{4.5498, 4.5498, nullptr, nullptr, true};
                }
                else if ((MAL2 < SEMC1 && MAL2 < SEMC2) || (SEMC1 > UBC1))
                {
                    return Trigger{4.5449, -4.5449, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.5419, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > MAC1 && SEMC4 > MAC4 && SEMC5 > MAC5)
            {
                if (((MAL2 > MAL1 && MAL2 > MAC1) || (MAL2 > MAC1 && MAL2 < UBC2)) && (MAL2 > MAL1 || MAL2 > SEMC3 || MAL2 < UBC2) && SEMC4 > SEMC5 && (SEMC1 < SEMC2 || SEMC1 < UBC1))
                {
                    return Trigger{4.5497, 4.5497, nullptr, nullptr, true};
                }
                else if (SEMC4 < SEMC5 && SEMC4 > UBC5 && SEMC5 > UBC5)
                {
                    return Trigger{4.5448, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.5418, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < MAC1)
            {
                if (MAC1 < UBC5)
                {
                    return Trigger{4.5496, 4.5496, StartRule_4_5496, nullptr, true};
                }
                else if (SEMC4 < SEMC5 && MAL2 < SEMC3 && MAL2 < SEMC2)
                {
                    return Trigger{4.5447, -4.5447, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.5417, 0, nullptr, nullptr, true};
                }
            }
            else if ((MAL2 < SEMC1 && MAL2 < SEMC2 && MAL2 < MAL1) || (SEMC4 < SEMC5 && MAL2 < SEMC1 && MAL2 < SEMC2))
            {
                return Trigger{4.5446, -4.5446, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.5416, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.53)
        {
            return Trigger{4.5399, 4.5399, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.52)
        {
            return Trigger{4.5299, 4.5299, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.49)
        {
            if (UBL2 > MAC2)
            {
                return Trigger{4.4946, -4.4946, nullptr, nullptr, true};
            }
            else if (SEMC13 < LB2C89 || MAC5 < LB2C89)
            {
                if (SEMC2 < MAC2 && MAL2 > MAL1 && MAL2 > MAC3 && MAL2 > MAC1 && SEMC1 > MAC1 && SEMC5 > SEMC8)
                {
                    return Trigger{4.4997, 4.4997, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4919, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > SEMC1 && MAL2 > MAC1)
            {
                if (C5_SEMTrend == -0.1 && SEMC5 > UBC5 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < SEMC3 && MAL2 < SEMC5)
                {
                    return Trigger{4.4949, -4.4949, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4999, 4.4999, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5 && C5_SEMTrend == -0.1 && SEMC2 < MAC2 && MAL2 > MAL1 && MAL2 > MAC3 && MAL2 > MAC1 && SEMC1 > MAC1 && SEMC1 < UBC1 && MAC5 > MAC8 && SEMC5 > SEMC8)
            {
                return Trigger{4.4998, 4.4998, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5 && C5_SEMTrend == -0.1 && MAL2 < MAC2 && MAL2 < MAC3 && SEMC1 < UBC1)
            {
                return Trigger{4.4948, -4.4948, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5 && C5_SEMTrend == -0.1 && MAL2 < MAC2 && (MAL2 > MAC3 || SEMC1 > UBC1))
            {
                return Trigger{4.4947, -4.4947, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.4919, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.48)
        {
            if (MAC2 > MAC3)
            {
                if (SEMC1 < UBC1)
                {
                    return Trigger{4.4899, 4.4899, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4849, -4.4849, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < LBC4 && SEMC5 < LBC3)
            {
                return Trigger{4.4898, 4.4898, nullptr, nullptr, true};
            }
            else if (SEMC5 < LBC3)
            {
                return Trigger{4.4897, 4.4897, nullptr, nullptr, true};
            }
            else if (SEMC3 < LB2C5 && SEMC2 < LB2C3 && SEMC1 < LB2C2)
            {
                return Trigger{4.4896, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC1 && MAL2 > SEMC1 && C1_SEMTrend != -0.1)
            {
                if (SEML2 < MAL2 && SEML1 < MAL2)
                {
                    return Trigger{4.4819, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4849, -4.4849, nullptr, nullptr, true};
                }
            }
            else if (C1_SEMTrend != -0.1 && MAL2 < SEMC1)
            {
                return Trigger{4.4848, -4.4848, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1)
            {
                return Trigger{4.4847, -4.4847, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC1 && SEMC1 > UBC1)
            {
                return Trigger{4.4846, -4.4846, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.4818, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.47)
        {
            if (SEMC3 < LB2C5)
            {
                return Trigger{4.4799, 4.4799, nullptr, nullptr, true};
            }
            else if (MAL2 > LB2C8 && MAL2 > MAC21)
            {
                return Trigger{4.4798, 4.4798, StartRule_4_4798, nullptr, true};
            }
            else if (SEMC5 < MAC1)
            {
                return Trigger{4.4797, 4.4797, StartRule_4_4797, nullptr, true};
            }
            else if (SEML2 > MAL2)
            {
                return Trigger{4.4749, -4.4749, nullptr, nullptr, true};
            }
            else if (MAC2 < MAC3 && SEMC8 > LBC4 && SEMC5 > LBC3)
            {
                return Trigger{4.4748, -4.4748, nullptr, nullptr, true};
            }
            else if (SEMC8 > MAC2 && SEMC8 > LBC4 && SEMC5 < LBC3)
            {
                return Trigger{4.4747, -4.4747, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.4719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.43)
        {
            if (SEMC3 > MAC3)
            {
                if (SEMC1 < LBC1)
                {
                    return Trigger{4.4399, 4.4399, nullptr, nullptr, true};
                }
                else if (SEMC1 > LBC1 && SEMC2 > LBC1)
                {
                    return Trigger{4.4349, -4.4349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4319, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 <= MAC3)
            {
                if (SEMC2 > LBC1 && MAL2 < MAC5)
                {
                    return Trigger{4.4348, -4.4348, nullptr, nullptr, true};
                }
                else if (SEMC1 > LBC1 && SEMC2 > LBC1)
                {
                    return Trigger{4.4318, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.42)
        {
            if (UBC1 < LBC5)
            {
                if (SEMC1 > MAC1)
                {
                    return Trigger{4.4299, 4.4299, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4249, -4.4249, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > MAC5)
            {
                return Trigger{4.4298, 4.4298, nullptr, nullptr, true};
            }
            else if (SEMC3 > SEMC13)
            {
                return Trigger{4.4219, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1 || (MAL2 < SEMC13 && SEMC1 > UBC1))
            {
                return Trigger{4.4248, -4.4248, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.4218, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.41)
        {
            if (SEMC1 >= MAC1)
            {
                if (MAC1 < LB2C89)
                {
                    if (SEMC5 > SEMC13 || SEMC8 > SEMC13 || SEMC5 > SEMC21)
                    {
                        return Trigger{4.4199, 4.4199, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.4149, 0, nullptr, nullptr, true};
                    }
                }
                else if (UBC1 < LBC5 && LBC5 < LBC13)
                {
                    return Trigger{4.4198, 4.4198, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4119, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < MAC1)
            {
                if (MAC1 < LB2C89)
                {
                    return Trigger{4.4148, -4.4148, nullptr, nullptr, true};
                }
                else if (UBL2 < LB2C5)
                {
                    return Trigger{4.4197, 0, nullptr, nullptr, true};
                }
                else if (MAL3 > MAL2)
                {
                    return Trigger{4.4196, 4.4196, nullptr, nullptr, true};
                }
                else if (UBC1 < LBC5 && SEMC1 > LBC1 && (SEMC1 > SEMC2 || SEMC1 > SEMC3))
                {
                    if (SEML2 > SEMC2 || SEML2 > SEMC3)
                    {
                        return Trigger{4.4195, 4.4195, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.4118, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 < LBC1 && MAL2 < MAL1 && MAL3 < MAL2)
                {
                    return Trigger{4.4147, -4.4147, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4117, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.39)
        {
            if (MAL2 < SEMC21)
            {
                if (SEMC5 > UBC5)
                {
                    return Trigger{4.3999, 4.3999, nullptr, nullptr, true};
                }
                else if (SEMC1 > UBC1)
                {
                    return Trigger{4.3949, -4.3949, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3919, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < MAC5)
            {
                if (SEMC1 > SEMC2 && SEMC2 > SEMC3 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && SEMC4 > SEMC8 && MAL2 > SEMC3 && MAL2 > MAL1 && MAC1 > MAC5 && SEMC3 > MAC5)
                {
                    return Trigger{4.3998, 4.3998, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3918, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5)
            {
                if (SEMC1 < MAC1)
                {
                    if (SEMC3 > SEMC4 || SEMC3 > SEMC5)
                    {
                        return Trigger{4.3997, 4.3997, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3917, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > SEMC5 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5)
                {
                    return Trigger{4.3996, 4.3996, nullptr, nullptr, true};
                }
                else if ((MAL2 < SEMC1 && MAL2 < SEMC2 && MAL2 < SEMC3) || (MAL2 < SEMC1 && MAL2 < SEMC5))
                {
                    return Trigger{4.3948, -4.3948, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3916, 0, nullptr, nullptr, true};
                }
            }
            else if ((SEMC4 < SEMC5 && MAL2 < SEMC1 && SEMC1 > MAC1) || (SEMC1 > UBC1) || (MAL2 < SEMC1 && MAL2 < MAL1))
            {
                return Trigger{4.3947, -4.3947, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.3915, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.37)
        {
            if (SEMC8 < SEMC13 && SEMC8 < LBC21 && MAC5 < MAC21)
            {
                return Trigger{4.3749, -4.3749, StartRule_4_3749, nullptr, true};
            }
            else
            {
                return Trigger{4.3719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.36)
        {
            return Trigger{4.3699, 4.3699, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.35)
        {
            if (MAL2 > UBC5 && SEMC5 > UBC5)
            {
                return Trigger{4.3599, 4.3599, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC5 && SEMC4 > UBC5)
            {
                return Trigger{4.3598, 4.3598, StartRule_4_3598, nullptr, true};
            }
            else if ((MAC1 < UBC5 && MAL2 < SEMC1 && MAL2 < SEMC2) || (MAC1 < UBC5 && SEMC1 > UBC1) || (MAC1 < UBC5 && MAL2 < MAL1) || (MAC1 < UBC5 && SEMC3 < SEMC5))
            {
                return Trigger{4.3549, -4.3549, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.3519, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.34)
        {
            if (MAL2 > UBC5 && MAL2 < SEMC21 && SEMC13 < LBC13)
            {
                if (MAC1 > MAC21 && MAC1 > UBC5 && MAC1 > UBC4 && SEMC1 < UBC1)
                {
                    return Trigger{4.3499, 4.3499, StartRule_4_3499, nullptr, true};
                }
                else if (SEMC4 > UBC4)
                {
                    return Trigger{4.3498, 4.3498, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3449, -4.3449, nullptr, StopRule_Negative_4_3449, true};
                }
            }
            else if (MAL2 > UBC5)
            {
                return Trigger{4.3497, 4.3497, nullptr, nullptr, true};
            }
            else if (MAC1 > UBC5 && SEMC1 < MAC1 && SEMC1 > SEMC5)
            {
                return Trigger{4.3496, 4.3496, StartRule_4_3496, nullptr, true};
            }
            else if (SEMC21 > UBC8)
            {
                if (SEMC3 > MAC3 && MAL2 < MAL1 && MAL2 < SEMC2)
                {
                    return Trigger{4.3448, -4.3448, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC13)
                {
                    return Trigger{4.3447, -4.3447, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3419, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 < MAC3 && MAL2 < MAC3)
            {
                if (MAL2 >= MAC5)
                {
                    return Trigger{4.3495, 4.3495, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC5)
                {
                    if (SEMC1 > SEMC3 || SEMC2 > SEMC3 || MAL1 > SEMC3 || MAL2 > SEMC3)
                    {
                        return Trigger{4.3494, 4.3494, StartRule_4_3494, nullptr, true};
                    }
                    else if (SEMC1 < SEMC3 && SEMC2 < SEMC3 && MAL1 < SEMC3 && MAL2 < SEMC3)
                    {
                        return Trigger{4.3446, -4.3446, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3418, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC2 < MAC2 && MAL2 < MAC2)
            {
                if (MAL2 >= MAC5)
                {
                    return Trigger{4.3493, 4.3493, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC5)
                {
                    if (SEMC1 > SEMC2 || SEMC1 > SEMC3 || MAL2 > SEMC2)
                    {
                        return Trigger{4.3492, 4.3492, nullptr, nullptr, true};
                    }
                    else if (SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC2)
                    {
                        return Trigger{4.3445, -4.3445, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3417, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC3 > MAC3 && SEMC2 > MAC2 && ((MAL2 < SEMC3 && MAL2 < SEMC2) || (MAL2 < SEMC2 && MAL2 < SEMC1)))
            {
                return Trigger{4.3444, -4.3444, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.3416, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.33)
        {
            if (SEMC13 < C4_C12_Lower && SEMC3 < SEMC13)
            {
                if (SEMC5 < SEMC13 && MAL2 < SEMC3)
                {
                    return Trigger{4.3349, -4.3349, StartRule_4_3349, StopRule_Negative_4_3349, true};
                }
                else
                {
                    return Trigger{4.3319, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1)
            {
                return Trigger{4.3399, 4.3399, StartRule_4_3399, nullptr, true};
            }
        }

        if (basicTrigger == 4.32)
        {
            if (SEMC5 < MAC5 && MAL2 < MAC5 && (SEMC3 > MAC3 || SEMC4 > MAC4 || SEMC2 > MAC2))
            {
                return Trigger{4.3289, 4.3289, nullptr, nullptr, true};
            }
            else if (MAL2 < UBC8)
            {
                if (MAC2 > UBC8 && MAC1 > UBC8)
                {
                    if (SEMC2 > MAC2)
                    {
                        return Trigger{4.3293, 4.3293, nullptr, nullptr, true};
                    }
                    else if (SEMC2 < MAC2 && SEMC2 > UBC8)
                    {
                        return Trigger{4.3292, 4.3292, StartRule_4_3292, StopRule_4_3292, true};
                    }
                    else if (SEMC2 < MAC2 && SEMC2 < UBC8)
                    {
                        return Trigger{4.3244, -4.3244, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3219, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC2 > UBC8 || MAC1 > UBC8)
                {
                    if ((SEMC2 < MAC2 && SEMC2 < UBC8) || (C5_SEMTrend == -0.1 && C4_SEMTrend == -0.1 && C3_SEMTrend == -0.1 && C2_SEMTrend == -0.1) || (SEMC1 < MAC1 && MAC1 > UBC8 && SEMC3 < SEMC5 && SEMC4 < SEMC5))
                    {
                        return Trigger{4.3243, -4.3243, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3218, 0, nullptr, nullptr, true};
                    }
                }
                else if (C5_SEMTrend != -0.1)
                {
                    if (MAL2 > SEMC5 && (SEMC2 > MAC2 || SEMC3 > MAC3 || SEMC4 > MAC4))
                    {
                        return Trigger{4.3291, 4.3291, StartRule_4_3291, nullptr, true};
                    }
                    else if (SEMC5 < MAC5 && MAL2 < SEMC5 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC4 < MAC4 && SEMC3 < SEMC5 && SEMC3 < SEMC4)
                    {
                        return Trigger{4.3242, -4.3242, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3217, 0, nullptr, nullptr, true};
                    }
                }
                else if ((SEMC3 < UBC8 && SEMC3 > MAC3 && SEMC3 < SEMC5) || (SEMC4 < UBC8 && SEMC4 > MAC3 && SEMC4 < SEMC5 && SEMC3 < MAC3) || (SEMC5 < UBC8 && SEMC5 > MAC3 && SEMC3 < MAC3 && SEMC4 < MAC4))
                {
                    return Trigger{4.3241, -4.3241, nullptr, nullptr, true};
                }
                else if ((SEMC3 < UBC8 || SEMC4 < UBC8) && MAL2 < SEMC3)
                {
                    return Trigger{4.3238, -4.3238, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3216, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 > UBC13 && SEMC8 > UBC8 && MAL2 > SEMC8 && MAL2 > SEMC13)
            {
                return Trigger{4.3299, 4.3299, nullptr, nullptr, true};
            }
            else if (SEMC8 > UBC8 && SEMC5 > UBC5 && MAC1 > UBC8 && MAL2 > UBC8 && MAC1 < UBC5 && MAL2 < UBC5 && SEMC5 > SEMC8)
            {
                return Trigger{4.3298, 4.3298, StartRule_4_3298, nullptr, true};
            }
            else if (C3_SEMTrend != -0.1 && SEMC3 < UBC3 && MAL2 > SEMC8 && MAL2 > SEMC3 && MAL2 > SEMC5)
            {
                return Trigger{4.3297, 4.3297, StartRule_4_3297, nullptr, true};
            }
            else if (C5_SEMTrend != -0.1 && SEMC5 < UBC5 && MAL2 > SEMC8 && MAL2 > SEMC5 && MAL2 > UBC5 && SEMC1 > MAC1 && MAL2 > MAC1)
            {
                return Trigger{4.3296, 4.3296, StartRule_4_3296, nullptr, true};
            }
            else if (MAL2 >= MAC21)
            {
                if (SEMC8 > UBC8 && SEMC5 > UBC5)
                {
                    if (SEMC5 > SEMC8 && SEMC4 > SEMC5 && SEMC3 > SEMC5 && MAL1 > MAC1 && MAL2 > MAC1)
                    {
                        return Trigger{4.3295, 4.3295, StartRule_4_3295, nullptr, true};
                    }
                    else if (SEMC5 > SEMC8 && MAC1 < UBC5 && SEMC1 > MAC1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAL1 > MAC1 && MAL2 > MAC1)
                    {
                        return Trigger{4.3294, 4.3294, StartRule_4_3294, nullptr, true};
                    }
                    else if (MAC1 > UBC5 && SEMC1 > MAC1 && MAL2 > UBC8 && MAC3 < UBC5 && C5_SEMTrend == -0.1 && C4_SEMTrend == -0.1 && C3_SEMTrend == -0.1 && (C2_SEMTrend == -0.1 || C2_SEMTrend == 1.1) && (SEMC5 < SEMC8 || SEMC4 < SEMC5 || SEMC3 < SEMC5 || MAL1 < MAC1 || MAL2 < MAC1))
                    {
                        return Trigger{4.3249, -4.3249, nullptr, nullptr, true};
                    }
                    else if (MAC1 > UBC5 && MAL2 > UBC8 && MAC3 < UBC5 && (SEMC5 < SEMC8 || SEMC4 < SEMC5 || SEMC3 < SEMC5 || MAL1 < MAC1 || MAL2 < MAC1))
                    {
                        return Trigger{4.3248, -4.3248, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3215, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 > UBC8)
                {
                    if (MAC1 > UBC5 && SEMC1 > MAC1 && MAL2 > UBC5 && MAL2 > UBC8 && MAC3 < UBC5 && C5_SEMTrend == -0.1 && C4_SEMTrend == -0.1 && C3_SEMTrend == -0.1 && (C2_SEMTrend == -0.1 || C2_SEMTrend == 1.1) && (SEMC5 < SEMC8 || SEMC4 < SEMC5 || SEMC3 < SEMC5 || MAL1 < MAC1 || MAL2 < MAC1))
                    {
                        return Trigger{4.3247, -4.3247, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.3214, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.3213, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC21)
            {
                if (MAC1 > UBC5 && MAL2 > UBC8 && MAC3 < UBC5 && C5_SEMTrend == -0.1 && C4_SEMTrend == -0.1 && C3_SEMTrend == -0.1 && (C2_SEMTrend == -0.1 || C2_SEMTrend == 1.1) && (SEMC5 < SEMC8 || SEMC4 < SEMC5 || SEMC3 < SEMC5 || MAL1 < MAC1 || MAL2 < MAC1))
                {
                    return Trigger{4.3246, -4.3246, nullptr, nullptr, true};
                }
                else if (MAC1 > UBC5 && MAL2 > UBC8 && MAC3 < UBC5 && (SEMC5 < SEMC8 || SEMC4 < SEMC5 || SEMC3 < SEMC5 || MAL1 < MAC1 || MAL2 < MAC1))
                {
                    return Trigger{4.3245, -4.3245, nullptr, nullptr, true};
                }
                else if (MAC1 < UBC8 && MAC2 > UBC8)
                {
                    return Trigger{4.3239, -4.3239, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.3212, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.31)
        {
            if (MAL2 > SEMC13 && SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC8 > SEMC21 && SEMC5 > SEMC21)
            {
                return Trigger{4.3199, 4.3199, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC13 && ((MAL2 < MAC1 && MAL2 < SEMC3) || (MAL2 < MAC1 && MAL2 < SEMC5)))
            {
                return Trigger{4.3149, -4.3149, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.3119, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.29)
        {
            if (MAL2 > UBC8)
            {
                if (SEMC5 > SEMC8 && SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC8 > SEMC21 && SEMC5 > SEMC21)
                {
                    return Trigger{4.2999, 4.2999, nullptr, nullptr, true};
                }
                else if (SEMC5 < SEMC8 && SEMC4 < SEMC5 && C5_SEMTrend == -0.1 && C4_SEMTrend == -0.1 && C3_SEMTrend == -0.1 && C2_SEMTrend == -0.1 && MAL2 < SEMC8 && MAL2 < SEMC5 && (MAL2 < SEMC13 || MAL2 < SEMC21))
                {
                    return Trigger{4.2949, -4.2949, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2919, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 <= UBC8)
            {
                if (SEMC8 > SEMC13 && SEMC8 > SEMC21 && SEMC5 > SEMC13 && SEMC5 > SEMC21 && SEMC3 > SEMC13 && SEMC3 > SEMC21 && (MAL2 > SEMC13 || MAL2 > SEMC21))
                {
                    return Trigger{4.2998, 4.2998, StartRule_4_2998, nullptr, true};
                }
                else if (MAL2 < SEMC2 && SEMC2 > LBC2 && (MAL2 < SEMC13 || MAL2 < SEMC21))
                {
                    return Trigger{4.2948, -4.2948, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2918, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.28)
        {
            if (SEMC5 >= UBC5)
            {
                if (C5_SEMTrend != -0.1 && MAL2 > SEMC5 && MAC1 > MAC21 && (SEMC3 > SEMC5 || SEMC3 > SEMC4 || SEMC4 > SEMC5) && MAL2 > MAC1 && MAL1 > MAC1 && MAL2 > SEMC5)
                {
                    return Trigger{4.2899, 4.2899, StartRule_4_2899, nullptr, true};
                }
                else if (((C5_SEMTrend == -0.1) || (MAL2 < SEMC5)) && SEMC3 < SEMC5 && SEMC4 < SEMC5)
                {
                    return Trigger{4.2849, -4.2849, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2819, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5)
            {
                if (SEML2 > MAL2 && SEML1 > MAL1 && SEML2 < SEMC1 && SEML1 < SEMC1 && MAL2 < SEMC1 && MAL2 < SEMC2)
                {
                    return Trigger{4.2848, -4.2848, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2818, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.27)
        {
            return Trigger{4.2799, 4.2799, StartRule_4_2799, StopRule_4_2799, true};
        }

        if (basicTrigger == 4.25)
        {
            if (MAC3 >= MAC5)
            {
                if (SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC3 > SEMC13)
                {
                    return Trigger{4.2599, 4.2599, nullptr, nullptr, true};
                }
                else if (SEMC8 > SEMC13 || SEMC5 > SEMC13 || SEMC3 > SEMC13)
                {
                    return Trigger{4.2598, 4.2598, nullptr, nullptr, true};
                }
                else if (SEMC8 < SEMC13 && SEMC5 < SEMC13 && SEMC3 < SEMC13)
                {
                    return Trigger{4.2549, -4.2549, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2519, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 < MAC5)
            {
                if ((MAL2 < SEMC1 && MAL2 < SEMC2) || (MAL2 < SEMC1 && SEMC1 > UBC1))
                {
                    return Trigger{4.2548, -4.2548, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2518, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.19)
        {
            if (C3_SEMTrend != -0.1 && SEMC3 < UBC3 && MAL2 > SEMC8 && MAL2 > SEMC3 && MAL2 > SEMC5)
            {
                return Trigger{4.1999, 4.1999, nullptr, nullptr, true};
            }
            else if (C2_SEMTrend != -0.1 && SEMC2 < UBC2 && MAL2 > SEMC8 && MAL2 > SEMC2 && MAL2 > SEMC5)
            {
                return Trigger{4.1998, 4.1998, nullptr, nullptr, true};
            }
            else if (C5_SEMTrend == 1.1 && C4_SEMTrend == 1.1 && MAL2 > SEMC8 && MAL2 > SEMC5 && MAL2 > SEMC4 && SEMC2 > SEMC3)
            {
                return Trigger{4.1997, 4.1997, nullptr, nullptr, true};
            }
            else if (MAC2 > UBC8 && MAC1 > UBC8)
            {
                if (SEMC2 < MAC2 && SEMC2 > UBC8)
                {
                    return Trigger{4.1996, 4.1996, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1 && SEMC1 > UBC5)
                {
                    return Trigger{4.1995, 4.1995, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC1 && SEMC1 > UBC5 && MAL2 > SEMC8 && C8_SEMTrend == 1.1 && SEMC2 > SEMC3 && SEMC3 > SEMC5)
                {
                    return Trigger{4.1994, 4.1994, nullptr, nullptr, true};
                }
                else if (MAC1 < MAC2 && SEMC2 < UBC8 && SEMC1 < UBC8)
                {
                    return Trigger{4.1949, -4.1949, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && SEMC2 > MAC2 && MAL2 > MAC1 && MAL1 > MAC1 && SEMC2 < SEMC5 && SEMC1 < SEMC4 && (MAL2 < SEMC1 || MAL2 < SEMC2))
                {
                    return Trigger{4.1948, -4.1948, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && SEMC2 > MAC2 && MAL2 > MAC1 && MAL1 > MAC1 && MAL2 < SEMC1 && MAL2 < SEMC2)
                {
                    return Trigger{4.1947, -4.1947, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1 && SEMC1 < UBC5 && SEMC2 > MAC2 && MAL2 < SEMC2)
                {
                    return Trigger{4.1946, -4.1946, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1919, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.1918, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.14)
        {
            if (C5_UBLB2_Dir == 1 && MAL2 > SEMC5 && MAL2 > LBC5)
            {
                if (SEMC1 <= UBC1 && SEMC2 > SEMC5 && SEMC2 > SEMC3)
                {
                    return Trigger{4.1499, 4.1499, nullptr, nullptr, true};
                }
                else if (SEMC1 > UBC1 || SEML1 > UBC1)
                {
                    return Trigger{4.1449, -4.1449, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1419, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_UBLB2_Dir == -1)
            {
                return Trigger{4.1448, -4.1448, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC5)
            {
                return Trigger{4.1447, -4.1447, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.1418, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.07)
        {
            if (((MAL2 > SEMC5 && MAL2 > MAC5) || MAC1 > MAC5) && MAL2 > MAC1 && SEMC2 > SEMC5)
            {
                return Trigger{4.0799, 4.0799, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC5 && MAC1 < MAC5 && SEMC1 < MAC1 && MAL2 < MAC1)
            {
                return Trigger{4.0749, -4.0749, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.08)
        {
            if (MAL2 > SEMC8)
            {
                if (MAL2 > SEMC5 && MAL2 > SEMC4 && SEMC2 > SEMC4)
                {
                    return Trigger{4.0899, 4.0899, StartRule_4_0899, nullptr, true};
                }
                else if (MAL2 > SEMC5)
                {
                    return Trigger{4.0898, 4.0898, StartRule_4_0898, nullptr, true};
                }
                else
                {
                    return Trigger{4.0819, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && MAC4 < MAC5 && MAL2 < MAC1 && (MAL2 < MAC2 || MAL2 < MAC3 || MAL2 < MAC4 && SEMC1 < MAC2 && SEMC1 < MAC3 && SEMC1 < MAC4 && SEMC1 < LBC1 && SEMC2 > MAC2 && SEMC3 > MAC3) && SEMC2 > SEMC5 && SEMC3 > SEMC5 && MAL2 > MAC13 && MAL2 > MAC21)
            {
                return Trigger{4.0897, 4.0897, nullptr, nullptr, true};
            }
            else if (MAL2 < LB2C5 && MAL2 < LB2C8 && MAL2 < LB2C4 && SEMC3 < LBC3)
            {
                return Trigger{4.0896, 4.0896, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC8 && MAC1 < MAC3 && MAC2 < MAC3 && MAL2 < LBC8)
            {
                return Trigger{4.0849, -4.0849, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0818, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.05)
        {
            if (C13_UBLB1_Dir == 1)
            {
                if (SEMC8 > MAC8 && SEMC13 < MAC13 && MAL2 > SEMC2 && MAL2 > LBC2)
                {
                    return Trigger{4.0599, 4.0599, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.0519, 0, nullptr, nullptr, true};
                }
            }
            else if (C13_UBLB1_Dir == -1)
            {
                if (SEMC4 < MAC4)
                {
                    if (MAC5 > UBC13 && MAC3 > UBC13)
                    {
                        return Trigger{4.0598, 4.0598, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.0518, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC2 < MAC4 && SEMC4 < MAC3 && UBC1 < MAC2)
                {
                    if (MAC5 > UBC13 && MAC3 > UBC13)
                    {
                        return Trigger{4.0597, 4.0597, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.0517, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < SEMC3)
                {
                    return Trigger{4.0549, -4.0549, nullptr, nullptr, true};
                }
                else if (SEMC4 > MAC4)
                {
                    return Trigger{4.0548, -4.0548, StartRule_4_0548, nullptr, true};
                }
                else
                {
                    return Trigger{4.0516, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.06)
        {
            if (SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC4 > MAC4)
            {
                if ((MAL2 > MAC1 || SEMC1 > MAC1) && SEMC1 < SEMC13 && SEMC2 < SEMC13)
                {
                    return Trigger{4.0699, 4.0699, StartRule_4_0699, nullptr, true};
                }
                else
                {
                    return Trigger{4.0619, 0, nullptr, nullptr, true};
                }
            }
            else if ((SEMC2 < MAC2 || SEMC3 < MAC3 || SEMC4 < MAC4) && MAL2 < MAC1)
            {
                return Trigger{4.0649, -4.0649, nullptr, nullptr, true};
            }
            else if (SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC4 < MAC4 && MAL2 < SEMC5)
            {
                return Trigger{4.0648, -4.0648, nullptr, nullptr, true};
            }
            else if (SEMC2 < MAC2 && SEMC3 < MAC3 && MAL2 < SEMC4)
            {
                return Trigger{4.0647, -4.0647, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0618, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.02)
        {
            if (MAL2 < MAC8)
            {
                return Trigger{4.0249, -4.0249, nullptr, nullptr, true};
            }
            else if (MAL2 >= MAC8 && SEMC1 < LBC1 && MAL2 < LBC5 && MAL2 < MAL1)
            {
                return Trigger{4.0299, 4.0299, nullptr, StopRule_4_0299, true};
            }
            else if (MAL2 > LBC5 && SEMC1 < SEMC5 && SEMC1 < MAC1)
            {
                return Trigger{4.0248, -4.0248, StartRule_4_0248, nullptr, true};
            }
            else if (MAL2 > LBC5 && MAL2 < SEMC5 && SEMC1 < SEMC5 && SEMC1 > MAC1)
            {
                return Trigger{4.0247, -4.0247, StartRule_4_0247, nullptr, true};
            }
            else
            {
                return Trigger{4.0219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.01)
        {
				
          
            if (SEMC2 < LB2C4 && SEMC3 < LBC2)
            {
                return Trigger{4.0199, 4.0199, nullptr, StopRule_4_0199, true};
            }
            else if (C13_SEMTrend != -0.1 && SEMC13 > SEMC21)
            {
                if (SEMC5 > MAC5 && SEMC4 > MAC4 && SEMC3 > MAC3)
                {
					if(SEMC2 < SEMC5 || SEMC3 < SEMC5 || SEMC4 < SEMC5)
                {
                    return Trigger{4.0149, -4.0149, nullptr, nullptr, true};
                }
					else 
					{
						return Trigger{4.0198, 4.0198, nullptr, nullptr, true};
					}
                }
                else if (SEMC5 > MAC5 && SEMC4 > MAC4)
                {
                    return Trigger{4.0148, -4.0148, nullptr, nullptr, true};
                }
                else if (SEMC5 > MAC5)
                {
					if(SEMC4 > LBC4)
					{
						if(MAC5 < MAC21)
                {
                    return Trigger{4.0147, -4.0147, nullptr, nullptr, true};
                }
						if(MAC5 >= MAC21)
						{
							if(MAL3 > MAC21 && MAL2 > MAC21 && MAL1 > MAC21)
							{								
								return Trigger{4.0146, -4.0146, nullptr, nullptr, true};
							}
							if(MAL3 < MAC21 || MAL2 < MAC21 || MAL1 < MAC21)
							{								
								return Trigger{4.0145, -4.0145, nullptr, nullptr, true}; 
							}
						}
					}
					else if(SEMC4 <= LBC4)
					{
						return Trigger{4.0197, 4.0197, nullptr, nullptr, true};
					}
                }
                else if (SEMC5 <= MAC5)
                {
                    if (SEMC2 < LB2C4)
                    {
                        return Trigger{4.0196, 4.0196, nullptr, nullptr, true};
                    }
                    else if (MAC1 < LBC5)
                    {
                        return Trigger{4.0144, -4.0144, nullptr, nullptr, true};
                    }
                    else if (C5_UBLB2_Dir == 1)
                    {
                        return Trigger{4.0195, 4.0195, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC5)
                    {
						if(SEMC1 < MAC5 && SEMC2 < MAC5 && SEMC3 < MAC5 && SEMC4 < MAC5)
						{
							
							return Trigger{4.0143, -4.0143, nullptr, nullptr, true};
						}
						else 
						{
							return Trigger{4.0194, 4.0194, nullptr, nullptr, true};
						}
                    }
                    else
                    {
                        return Trigger{4.0119, 4.0119, nullptr, nullptr, true};
                    }
                }
            }
            else if (C13_SEMTrend != -0.1)
            {
				if(SEMC13 < MAC13)
                {
					if(MAL2 > SEMC13)
					{
						return Trigger{4.0195, 4.0195, nullptr, nullptr, true};
                }
                else
                {
						return Trigger{4.0118, 4.0118, nullptr, nullptr, true};
            }
            }
				if(SEMC13 > MAC13)
            {
                return Trigger{4.0142, -4.0142, nullptr, nullptr, true};
            }
        }
			else if(SEMC5 > UBC13 || SEMC5 > UBC21)
			{
				if(SEMC5 < MAC5 && C5_UBLB2_Dir == 1 && MAC1 < MAC5)
				{
					return Trigger{4.0175, 4.0175, nullptr, nullptr, true};
				}
				else 
				{
					return Trigger{4.0174, 4.0174, nullptr, nullptr, true};
				}
			}
            else if (C5_UBLB2_Dir == 1 && MAC1 < LBC5)
            {
                if (MAL2 > SEMC3)
                {
                    return Trigger{4.0117, 4.0117, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.0141, -4.0141, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > SEMC3)
            {
                return Trigger{4.0139, -4.0139, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0138, -4.0138, nullptr, nullptr, true};
            }
        }


        if (basicTrigger == 1.99)
        {
            if (C5_UBLB2_Dir == 1)
            {
                return Trigger{1.9999, 1.9999, nullptr, nullptr, true};
            }
            else if (SEMC2 < UBC1 && SEMC1 > UBC1 && MAL3 < MAL2 && SEMC1 > SEMC2)
            {
                return Trigger{1.9919, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{1.9949, -1.9949, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.98)
        {
            if (C8_UBLB2_Dir == 1)
            {
                return Trigger{1.9899, 1.9899, nullptr, nullptr, true};
            }
            else if (SEMC5 < UBC5 && MAC1 < UBC5 && (C13_UBLB2_Dir == 1 || C21_UBLB2_Dir == 1))
            {
                return Trigger{1.9898, 1.9898, nullptr, nullptr, true};
            }
            else if (SEMC13 > UBC13 && SEMC8 > UBC8 && LB2C3 < MAC5 && LB2C2 > MAC5 && SEMC5 > UBC5 && LBC1 > UBC5 && UB2C13 > UB2C21 && MAL2 > SEMC13)
            {
                return Trigger{1.9897, 1.9897, nullptr, nullptr, true};
            }
            else if (LBC2 > UBC5 && MAC1 > MAC2)
            {
                return Trigger{1.9896, 1.9896, nullptr, nullptr, true};
            }
            else if (MAC2 > UBC5 && SEMC2 < MAC1 && SEMC1 < MAC1 && SEMC1 < MAC2)
            {
                return Trigger{1.9898, 1.9898, nullptr, nullptr, true};
            }
            else if (MAC2 > UBC5)
            {
                if (MAL2 > UBC2)
                {
                    if (SEMC1 > SEMC5 && (SEMC1 > SEMC2 || SEMC2 > SEMC3))
                    {
                        return Trigger{1.9895, 1.9895, nullptr, nullptr, true};
                    }
                    else if ((SEMC1 < SEMC5 || (SEMC1 > SEMC2 && SEMC2 > SEMC3)) && MAL2 > UBC5 && SEMC1 > UBC5)
                    {
                        return Trigger{1.9849, -1.9849, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{1.9819, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > UBC3)
                {
                    if (SEMC1 < UBC2 && SEML1 < UBC2 && SEML2 < UBC2 && SEMC8 > SEMC13)
                    {
                        return Trigger{1.9894, 1.9894, nullptr, StopRule_1_9894, true};
                    }
                    else if ((SEMC1 > UBC2 || SEML1 > UBC2 || SEML2 > UBC2) && MAL2 > UBC5 && SEMC1 > UBC5)
                    {
                        return Trigger{1.9848, -1.9848, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{1.9818, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > UBC5 && SEMC1 > UBC5)
                {
                    return Trigger{1.9847, -1.9847, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9817, 0, nullptr, nullptr, true};
                }
            }
            else if (LBC1 > UBC3)
            {
                if (SEML2 < MAL2)
                {
                    return Trigger{1.9846, -1.9846, StartRule_1_9846, nullptr, true};
                }
                else
                {
                    return Trigger{1.9845, -1.9845, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > LBC3 && SEMC1 < LBC1 && SEMC1 < UBC5 && LBC1 > UBC5 && MAL2 < MAL1 && MAL1 < MAC1)
            {
                return Trigger{1.9893, 1.9893, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{1.9844, -1.9844, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.97)
        {
            if (SEMC5 < UBC5 && MAC1 < UBC5)
            {
                if (C2_UBLB2_Dir == -1)
                {
                    return Trigger{1.9749, -1.9749, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9719, 0, nullptr, nullptr, true};
                }
            }
            else if (L1_C2_S_Cont_MAC == -1)
            {
                if ((SEMC5 < UBC5 || SEMC3 < UBC5) && MAC1 > UBC5)
                {
                    return Trigger{1.9799, 1.9799, nullptr, nullptr, true};
                }
                else if (MAC1 > UBH2 && MAL1 > SEMC3 && SEML2 > MAL2)
                {
                    return Trigger{1.9798, 1.9798, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9748, -1.9748, nullptr, nullptr, true};
                }
            }
            else if (L1_C2_S_Cont_SEM == 0)
            {
                if (SEMC2 < UBC1 && MAC1 > UBH2 && MAL1 > UBC2 && (MAL2 > SEMC3 || MAL2 > SEMC4))
                {
                    return Trigger{1.9797, 1.9797, nullptr, nullptr, true};
                }
                else if (SEMC2 > UBC1 && MAC1 > UBH2 && MAL1 > UBC2 && (MAL2 > SEMC5 || MAL2 > SEMC4) && SEMC1 < SEMC2 && (MAC1 > SEMC4 || MAC1 > SEMC5))
                {
                    return Trigger{1.9796, 1.9796, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9747, -1.9747, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5 && MAC1 > UBC5)
            {
                if (SEMC4 > UBC4 && SEMC1 > SEMC2 && SEMC2 > SEMC3)
                {
                    return Trigger{1.9795, 1.9795, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9746, -1.9746, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 >= UBC5 && MAC1 > UBH2 && MAL1 > UBC2)
            {
                if (MAC2 > UBC5 && SEMC5 > MAC1 && SEMC5 < UBC1 && SEML1 < UBC1 && SEML2 < UBC1)
                {
                    return Trigger{1.9794, 1.9794, nullptr, nullptr, true};
                }
                else if (SEMC1 > SEMC2)
                {
                    return Trigger{1.9745, -1.9745, nullptr, nullptr, true};
                }
                else if (SEMC1 <= SEMC2 && SEMC2 > UBC1 && MAL3 > MAL2 && MAL2 > MAL1 && SEML2 > MAL2 && SEML2 < SEML1 && SEML1 > MAL1 && SEML1 < SEMC1 && (SEML1 < UBC1 || SEML2 < UBC1))
                {
                    return Trigger{1.9793, 1.9793, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9744, -1.9744, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{1.9743, -1.9743, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.96)
        {
            if (C3_UBLB2_Dir == 1)
            {
                return Trigger{1.9619, 1.9619, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC1 && MAL2 < SEMC2)
            {
                return Trigger{1.9649, -1.9649, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{1.9618, 1.9618, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.95)
        {
            if (C1_UBLB2_Dir == 1 && LB2C1 > MAC2)
            {
                return Trigger{1.9519, 0, nullptr, nullptr, true};
            }
            else if (SEMC13 > MAC2)
            {
                return Trigger{1.9549, -1.9549, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC2)
            {
                if (cParam.C2UB1_C2MAC == 0 && MAC2 > UBC5)
                {
                    return Trigger{1.9599, 1.9599, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9548, -1.9548, nullptr, nullptr, true};
                }
            }
            else if (cParam.C2UB1_C2MAC == 0)
            {
                return Trigger{1.9598, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{1.9518, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.94)
        {
            if (SEMC13 > UBC13 && SEMC8 > UBC8 && SEMC8 < SEMC13)
            {
                if (SEMC2 < MAC2 && SEMC3 < UBC3)
                {
                    return Trigger{1.9499, 1.9499, StartRule_1_9499, nullptr, true};
                }
                else if (SEMC3 > UBC3)
                {
                    return Trigger{1.9449, -1.9449, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9419, 0, nullptr, nullptr, true};
                }
            }
            else if (LB2C3 < MAC5)
            {
                if (LB2C2 > MAC5)
                {
                    if (C2_UBLB2_Dir == -1)
                    {
                        if (LBC2 > MAC3)
                        {
                            return Trigger{1.9498, 1.9498, nullptr, nullptr, true};
                        }
                        else if (SEMC3 < UBC3 && SEMC2 < MAC2 && SEMC2 > LBC2)
                        {
                            return Trigger{1.9497, 1.9497, nullptr, nullptr, true};
                        }
                        else if (SEMC3 > UBC3)
                        {
                            return Trigger{1.9448, -1.9448, StartRule_1_9448, nullptr, true};
                        }
                        else
                        {
                            return Trigger{1.9418, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC3 > UBC3)
                    {
                        return Trigger{1.9447, -1.9447, StartRule_1_9447, nullptr, true};
                    }
                    else if (SEMC2 < MAC2 && SEMC3 > MAC3)
                    {
                        if (LBC2 < MAC3 && C2_UBLB2_Dir == 1)
                        {
                            if (UBC1 < MAC2)
                            {
                                return Trigger{1.9496, 1.9496, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{1.9446, -1.9446, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{1.9417, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{1.9416, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{1.9445, -1.9445, StartRule_1_9445, nullptr, true};
                }
            }
            else if (LB2C3 >= MAC5)
            {
                if (MAC1 < MAC3)
                {
                    return Trigger{1.9444, -1.9444, nullptr, nullptr, true};
                }
                else if (MAL1 < MAC3 && MAC2 < UBC5)
                {
                    return Trigger{1.9443, -1.9443, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC3 && MAC2 < UBC5)
                {
                    return Trigger{1.9442, -1.9442, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9441, -1.9441, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.9)
        {
            return Trigger{6.9, -6.9, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.99)
        {
            if (MAL2 < MAC5 && SEMC2 > MAC2 && MAL2 > MAC2 && SEMC1 > MAC1 && MAL2 > MAC1 && MAC1 > SEMC5 && SEMC1 > SEMC5 && MAC1 > SEMC4 && SEMC1 > SEMC4 && SEMC1 > SEMC3 && MAC2 > SEMC5 && SEMC2 > SEMC5 && MAC2 > SEMC4 && SEMC2 > SEMC4 && cParam.C5_Odd_Stage != -1 && C5_SEMTrend != -0.1)
            {
                return Trigger{7.9989, 7.9989, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC5 && SEMC1 > MAC1 && MAL2 > MAC1 && MAC1 > SEMC5 && SEMC1 > SEMC5 && MAC1 > SEMC4 && SEMC1 > SEMC4 && SEMC1 > SEMC3 && SEMC2 > SEMC3 && SEMC2 > SEMC4 && cParam.C5_Odd_Stage != -1 && C5_SEMTrend != -0.1)
            {
                return Trigger{7.9988, 7.9988, nullptr, nullptr, true};
            }
            else if (SEMC5 < MAC5)
            {
                if (MAL2 < LB2C5)
                {
                    if (C5_SEMShortTrend != 0 && MAL2 > SEMC1 && MAL2 > SEMC2 && MAL3 > LB2C3 && MAL3 > LBC1 && MAL2 > LB2C8 && SEMC8 > MAC8 && SEMC1 < LB2C5 && SEMC1 < LBC1 && SEMC1 < SEMC2 && SEMC2 < LB2C5 && SEMC2 < LBC1 && SEMC2 < SEMC3 && SEMC3 < LBC3 && SEMC3 < SEMC4 && SEMC3 < SEMC5)
                    {
                        return Trigger{7.9999, 7.9999, nullptr, nullptr, true};
                    }
                    else if (C5_SEMShortTrend == 0 && MAL2 < LB2C13 && MAC1 < MAC13 && SEMC3 < LBC3 && SEMC3 < MAC13 && SEMC5 < MAC13)
                    {
                        return Trigger{7.9998, 0, nullptr, nullptr, true};
                    }
                    else if (C5_SEMShortTrend == 0 && MAL2 < LBC13 && MAL3 > LBC1 && MAL3 > LB2C3 && SEMC3 < MAC3 && SEML1 < MAL2 && MAL2 < LB2C8 && MAL2 < LB2C4 && MAC1 < MAC13 && SEMC3 < LBC3 && SEMC3 < MAC13 && SEMC5 < MAC13)
                    {
                        return Trigger{7.9997, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC1 < MAC1 && SEMC1 < MAC2 && SEMC1 < MAC3 && MAC1 < MAC3 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC4) && MAL2 < MAC1 && SEMC3 < MAC3)
                    {
                        return Trigger{7.9949, -7.9949, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.9919, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 < LB2C5 || MAL3 < LB2C5)
                {
                    if (cParam.C5_Odd_Stage == 1 && MAL2 < LBC2 && MAL2 > SEMC1 && MAL2 < MAC1 && MAL3 < MAL2 && MAL2 < SEMC3 && SEMC1 < LB2C5 && SEMC1 < LBC1 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC3 < MAC3 && LB2C3 < LB2C5 && SEMC3 < SEMC5 && SEMC5 < MAC5 && SEMC8 > MAC8)
                    {
                        return Trigger{7.9996, 7.9996, StartRule_7_9996, nullptr, true};
                    }
                    else if (MAL2 < LBC5 && SEMC1 < MAC2 && SEMC1 < MAC3 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC1 && SEMC1 < MAC1 && SEMC8 < MAC8 && ((SEMC2 > LBC2 && MAL2 < SEMC2) || (SEMC2 < MAC2 && MAL2 < LBC2 && MAL2 < SEMC3 && SEMC3 > LBC3)) && SEMC5 < SEMC8)
                    {
                        return Trigger{7.9948, -7.9948, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.9918, 0, nullptr, nullptr, true};
                    }
                }
                else if (C5_SEMShortTrend != 0)
                {
                    if (SEMC5 < MAC1 && SEMC1 < SEMC5 && SEMC1 < MAC1 && SEMC4 < MAC1 && SEMC3 < MAC1 && SEMC2 < MAC1 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAC1 < MAC2 && MAC1 < MAC3 && MAC1 < MAC5 && SEMC2 < LBC2 && MAC2 < MAC3 && MAC2 < MAC5 && SEMC2 < SEMC5 && SEMC3 < LBC3 && MAC3 < MAC5 && SEMC3 < SEMC5 && SEMC4 < MAC4 && SEMC2 < SEMC4 && SEMC3 < SEMC4 && SEMC4 < SEMC5)
                    {
                        return Trigger{7.9995, 7.9995, nullptr, nullptr, true};
                    }
                    else if (SEMC5 < MAC1 && SEMC1 > SEMC5 && SEMC1 > MAC1 && SEMC4 < MAC1 && SEMC3 < MAC1 && MAL2 > MAC1 && MAL2 > MAC2 && MAL2 > SEMC5 && MAL2 > SEMC3 && MAC1 > MAC2 && SEMC1 > SEMC2 && SEMC1 > SEMC3 && SEMC1 > SEMC4 && SEMC2 > SEMC3 && SEMC2 > SEMC5 && SEMC2 > MAC2)
                    {
                        return Trigger{7.9994, 7.9994, nullptr, nullptr, true};
                    }
                    else if (SEMC4 < MAC1 && SEMC3 < MAC1 && SEMC2 < MAC1 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && SEMC1 < SEMC5 && SEMC1 < MAC1 && MAC1 < MAC2 && MAC1 < MAC3 && MAC1 < MAC5 && SEMC2 < MAC2 && MAC2 < MAC3 && MAC2 < MAC5 && SEMC2 < SEMC5 && SEMC3 < MAC3 && MAC3 < MAC5 && SEMC3 < SEMC5 && SEMC4 < MAC4 && SEMC2 < SEMC4 && SEMC3 < SEMC4 && SEMC5 > SEMC4 && SEMC5 > MAC1)
                    {
                        return Trigger{7.9993, 7.9993, nullptr, nullptr, true};
                    }
                    else if (SEMC1 < MAC1 && SEMC1 < MAC2 && SEMC1 < MAC3 && MAC1 < MAC3 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC4) && MAL2 < MAC1 && SEMC3 < MAC3)
                    {
                        return Trigger{7.9947, -7.9947, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.9917, 0, nullptr, nullptr, true};
                    }
                }
                else if (cParam.C5_Odd_Stage == -1 && MAL2 > MAC5 && MAL2 > MAC1 && MAC1 > MAC5 && SEMC1 > MAC1 && SEMC1 > MAL2 && SEMC1 < SEMC8 && MAC2 < MAC5 && SEMC2 > MAC2 && SEMC2 < SEMC8 && MAC3 < MAC5 && SEMC3 > MAC3 && SEMC3 < SEMC8 && SEMC5 < MAC5 && SEMC5 < SEMC8)
                {
                    return Trigger{7.9945, -7.9945, StartRule_7_9945, nullptr, true};
                }
                else if (MAL2 < MAC1 && SEMC1 < MAC1 && ((SEMC2 > LBC2 && MAL2 < SEMC2) || (SEMC2 < MAC2 && MAL2 < LBC2 && MAL2 < SEMC3 && SEMC3 > LBC3)))
                {
                    return Trigger{7.9944, -7.9944, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1 && SEMC1 < MAC2 && SEMC1 < MAC3 && MAC1 < MAC3 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC4) && MAL2 < MAC1 && SEMC3 < MAC3)
                {
                    return Trigger{7.9946, -7.9946, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9916, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 >= MAC5)
            {
                if (MAL2 > MAC1 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > MAC5 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC1 > MAC1)
                {
                    return Trigger{7.9992, 7.9992, nullptr, StopRule_7_9992, true};
                }
                else if (SEMC5 < UBC5 && C5_SEMTrend != -0.1 && SEMC1 > SEMC5 && SEMC1 > MAC1 && SEMC4 < MAC1 && SEMC3 < MAC1 && MAL2 > MAC1 && MAL2 > MAC2 && MAL2 > SEMC5 && MAL2 > SEMC3 && MAC1 > MAC2 && SEMC1 > SEMC2 && SEMC1 > SEMC3 && SEMC1 > SEMC4 && SEMC2 > SEMC3 && SEMC2 > SEMC5 && SEMC2 > MAC2)
                {
                    return Trigger{7.9991, 7.9991, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC5)
                {
                    return Trigger{7.9987, 0, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC5 && MAL2 < LBC2 && MAL2 < MAC1 && C5_SEMTrend == -0.1 && (MAC1 < SEMC5 || SEMC5 < UBC5))
                {
                    return Trigger{7.9943, -7.9943, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC5 && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < MAC1 && C5_SEMTrend == -0.1 && (MAC1 < SEMC5 || SEMC5 < UBC5))
                {
                    return Trigger{7.9942, -7.9942, StartRule_7_9942, nullptr, true};
                }
                else if (MAL2 > MAC5 && (SEMC2 > MAC2 || SEMC3 > MAC3) && C5_SEMTrend == -0.1 && (MAC1 < SEMC5 || SEMC5 < UBC5))
                {
                    return Trigger{7.9941, -7.9941, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9915, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.98)
        {
            if (MAC2 > LBC13 && MAC1 > LB2C13 && MAL1 > LB2C21 && SEMC3 < LBC2)
            {
                if (MAL1 > LB2C5)
                {
                    return Trigger{7.9899, 7.9899, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9849, -7.9849, nullptr, nullptr, true};
                }
            }
            else if (MAC2 > LBC13 && MAC1 > LB2C13 && MAL1 > LB2C21 && SEMC2 < LBC1)
            {
                return Trigger{7.9898, 7.9898, nullptr, nullptr, true};
            }
            else if ((MAC2 < LBC13 || MAC1 < LB2C13 || MAL1 < LB2C21) && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3 && MAL3 > LB2C3)
            {
                return Trigger{7.9848, -7.9848, nullptr, nullptr, true};
            }
            else if (MAL2 < LB2C4 && SEMC2 < LBC2 && MAL1 > LB2C5 && MAL3 < LB2C3)
            {
                return Trigger{7.9897, 7.9897, nullptr, nullptr, true};
            }
            else if (SEMC2 > LBC1 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && MAL2 < SEMC3)
            {
                return Trigger{7.9847, -7.9847, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.9819, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.97)
        {
            return Trigger{7.9749, -7.9749, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.96)
        {
            return Trigger{7.9649, -7.9649, nullptr, nullptr, true};
        }


        if (basicTrigger == 7.95) { 
			
				

			if(MAC2 > MAC3 && MAC1 > MAC2)
        {
				return Trigger{7.9599, 7.9599, nullptr, nullptr, true};
            }
            else if (C2_SEMTrend != -0.1)
            {
				if(SEMC2 <= UBC2)
				{
					if(MAC3 < MAC13 || MAC5 < MAC8)
            {
						if(SEMC13 < MAC3 || SEMC21 < MAC3)
						{
							if( MAC1 > MAC2 && SEMC1 < MAC2 && (MAL2 > SEMC5 || MAL2 > SEMC3) 
							&& (MAL1 < LBC5 || SEML1 < LBC5 || MAL2 < LBC5 || SEML2 < LBC5
							|| MAL3 < LBC5 || SEML3 < LBC5 || MAC1 < LBC5 || SEMC1 < LBC5) 
							&& C1_UBLB2_Dir == 1 && MAC1 < MAC5 && MAL2 < MAC5 && SEMC21 < MAC5
							&& (SEMC5 < SEMC21 || SEMC5 < SEMC13) )
							{
								return Trigger{7.9598, 7.9598, nullptr, nullptr, true};
							}
							else if(MAC1 < MAC3 && (MAC1 < MAC2 || SEMC1 > MAC2))
                {
                    return Trigger{7.9549, -7.9549, nullptr, nullptr, true};
                }
							else if(MAL2 < SEMC5 && MAL2 < SEMC3 && MAC1 < MAC3)
                        {
                            return Trigger{7.9548, -7.9548, nullptr, nullptr, true};
                        }
							else if(MAL1 > LBC5 && SEML1 > LBC5 && MAL2 > LBC5 && SEML2 > LBC5
							&& MAL3 > LBC5 && SEML3 > LBC5 && MAC1 > LBC5 && SEMC1 > LBC5 && MAC1 < MAC3)
                            {
                                return Trigger{7.9547, -7.9547, nullptr, nullptr, true};
                            }
							else if(SEMC21 > MAC5 && MAC1 < MAC3)
                                {
                                    return Trigger{7.9546, -7.9546, nullptr, nullptr, true};
                                }
							else if(MAC1 < MAC3)
                            {
                                return Trigger{7.9545, -7.9545, nullptr, nullptr, true};
                            }
							else if(MAL2 < MAC2)
                        {
								return Trigger{7.9538, -7.9538, nullptr, nullptr, true};
                        }
                        else
                        {
								return Trigger{7.9519, 0, nullptr, nullptr, true};
                        }
                    }
						else if(MAC1 >= MAC3)
						{
							if(MAC1 > MAC21 || MAC3 > MAC21)
							{
								if(SEMC1 < LBC1)
								{
									return Trigger{7.9597, 7.9597, nullptr, nullptr, true};
                }
								else 
                {
									return Trigger{7.9518, 0, nullptr, nullptr, true};
								}
							}
							else 
                    {
                        return Trigger{7.9544, -7.9544, nullptr, nullptr, true};
                    }
						}
						else if(MAC1 < MAC3)
                    {
							return Trigger{7.9543, -7.9543, nullptr, nullptr, true}; 
						}
					}
					else if(MAC3 > MAC13 && MAC5 > MAC8)
					{
						return Trigger{7.9596, 7.9596, nullptr, nullptr, true};
                    }
                    else
                    {
						return Trigger{7.9517, 0, nullptr, nullptr, true};
                    }
                }
				else if(SEMC2 > UBC2)
				{
					if(MAC1 > MAC3)
					{
						if(MAL2 > MAC3 || MAL2 > MAC1)
						{
							return Trigger{7.9595, 7.9595, nullptr, nullptr, true};
						}
                else
                {
							return Trigger{7.9516, 0, nullptr, nullptr, true}; 
                }
            }
					else 
            {
                return Trigger{7.9542, -7.9542, nullptr, nullptr, true};
            }
				}
            }
            else if (C2_SEMTrend == -0.1)
            {
				if(C2_UBLB1_Dir == -1)
				{
					return Trigger{7.9541, -7.9541, nullptr, nullptr, true};
				}
				else if(C2_UBLB1_Dir == 1 && MAC1 > MAC3 && SEMC2 < UBC2 && MAL2 > MAC2)
				{
					return Trigger{7.9594, 7.9594, nullptr, nullptr, true}; 
				}
				else if(MAL2 < MAC2)
				{
					return Trigger{7.9539, -7.9539, nullptr, nullptr, true};
				}
            else
            {
					return Trigger{7.9515, 7.9515, nullptr, nullptr, true};
            }
        }
        }


        
			
				

            
            
                
            
            
            
                
                
                    
                
                
                
                    
                    
                        
                        
                            
                        
                        
                        
                            
                        
                        
                        
                            
                        
                        
                        
                            
                        
                    
                    
                    
                        
                        
                            
                            
                                
                            
                            
                            
                                
                            
                            
                            
                                
                            
                        
                        
                        
                            
                            
                                
                                
                                    
                                
                                
                                
                                    
                                
                            
                            
                            
                                
                            
                        
                        
                        
                            
                        
                        
                        
                            
                        
                    
                
                
                
                    
                    
                        
                    
                    
                    
                        
                    
                    
                    
                        
                    
                
                
                
                    
                
            
            
            
                
            
            
            
                
            
        

        if (basicTrigger == 7.94)
        {
            if (MAL2 >= LBC2 && C3_SEM_MA_ConfBreak == 1 && SEMC3 > MAC3)
            {
                return Trigger{7.9499, 7.9499, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.9449, -7.9449, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.93)
        {
            if (C2_MAC_Pivot_Trend == 1 && C5_MAC_Pivot_Trend == 1)
            {
                if (LB2C8 > LB2C13)
                {
                    return Trigger{7.9399, 7.9399, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9319, 0, nullptr, nullptr, true};
                }
            }
            else if (C2_MAC_Pivot_Trend == 1 || C5_MAC_Pivot_Trend == 1)
            {
                if (MAL2 > MAL1 || UBC1 < SEMC4)
                {
                    return Trigger{7.9349, -7.9349, StartRule_7_9349, nullptr, true};
                }
                else
                {
                    return Trigger{7.9348, -7.9348, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > LBC5)
            {
                return Trigger{7.9398, 7.9398, nullptr, nullptr, true};
            }
            else if (C3_C5_LLB2_Cont_MAC == 1)
            {
                if (SEMC1 < SEMC5)
                {
                    return Trigger{7.9397, 7.9397, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9318, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 < LB2C8)
            {
                if (UBC1 > SEMC4 && MAL2 < SEMC4)
                {
                    return Trigger{7.9347, -7.9347, nullptr, nullptr, true};
                }
                else if (UBC1 < SEMC4 && MAL2 > SEMC1 && MAL2 > SEMC2)
                {
                    return Trigger{7.9396, 7.9396, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9317, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > SEMC4 && MAL2 < SEMC4 && MAC1 < LBC5 && SEMC5 < LBC5 && SEMC1 > SEMC2)
            {
                return Trigger{7.9395, 7.9395, nullptr, nullptr, true};
            }
            else if (MAC1 > SEMC4 && MAL2 < SEMC4 && MAC1 < LBC5 && SEMC5 < LBC5 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC3 < SEMC4 && SEMC4 < SEMC5)
            {
                return Trigger{7.9394, 7.9394, nullptr, nullptr, true};
            }
            else if (MAL2 < MAL1)
            {
                return Trigger{7.9346, -7.9346, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.9316, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.92)
        {
            if (MAL2 > LB2C21 && MAL3 < LB2C21)
            {
                return Trigger{7.9299, 7.9299, nullptr, nullptr, true};
            }
            else if (MAL2 < LB2C21 && MAL3 < LB2C21)
            {
                return Trigger{7.9249, -7.9249, nullptr, nullptr, true};
            }
            else if (SEMC5 < LBC1 && MAL2 > SEMC5)
            {
                return Trigger{7.9248, -7.9248, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC5 && MAC1 > LBC5)
            {
                return Trigger{7.9298, 7.9298, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.9219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.91)
        {
            if (MAL2 < SEMC21)
            {
                if (SEMC1 > UBC1 && MAL2 > UBC5)
                {
                    return Trigger{7.9147, -7.9147, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9118, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > SEMC2 && SEMC1 > SEMC2)
            {
                return Trigger{7.9199, 7.9199, nullptr, nullptr, true};
            }
            else if (MAL3 > UBC1)
            {
                return Trigger{7.9198, 7.9198, nullptr, nullptr, true};
            }
            else if (SEMC1 > SEMC2 && MAC1 > SEMC3)
            {
                return Trigger{7.9197, 7.9197, StartRule_7_9197, nullptr, true};
            }
            else if (SEMC1 < SEMC2)
            {
                if (MAL2 < MAL1 && MAC1 > SEMC3 && MAL2 > MAC1 && MAL1 > MAC1 && MAL2 > SEML1)
                {
                    return Trigger{7.9196, 7.9196, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.9149, -7.9149, nullptr, nullptr, true};
                }
            }
            else if (SEML1 > MAL2 && MAL3 < UBC1 && MAL2 < SEMC2 && MAC1 < SEMC3)
            {
                return Trigger{7.9148, -7.9148, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.9119, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.89)
        {
            if (SEMC5 < UBC5 && MAC1 > UBC5)
            {
                if (MAL2 < UBC5 && MAC1 < UBC3)
                {
                    return Trigger{7.8999, 7.8999, StartRule_7_8999, nullptr, true};
                }
                else if (SEMC3 < UBC3 && SEMC1 < UBC5 && SEMC2 > SEMC3 && MAL2 > SEMC1)
                {
                    return Trigger{7.8998, 7.8998, StartRule_7_8998, nullptr, true};
                }
                else if (MAL2 < SEMC2 && MAL2 < SEMC3 && (MAL2 > UBC5 || MAC1 > UBC3))
                {
                    return Trigger{7.8949, -7.8949, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8919, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5 && MAC1 < UBC5)
            {
                if (MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < MAC1 && MAL2 > MAC2)
                {
                    return Trigger{7.8948, -7.8948, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8918, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5 && MAC1 > UBC5)
            {
                if (SEMC2 > SEMC3)
                {
                    if (SEMC5 > UBC3 && MAL2 > SEMC1)
                    {
                        return Trigger{7.8997, 7.8997, nullptr, nullptr, true};
                    }
                    else if (LBC1 > UBC3 && MAL2 > SEMC1)
                    {
                        return Trigger{7.8996, 7.8996, StartRule_7_8996, nullptr, true};
                    }
                    else if (SEMC3 > SEMC4 && SEMC4 < SEMC5 && MAL2 > UBC3)
                    {
                        return Trigger{7.8995, 7.8995, StartRule_7_8995, nullptr, true};
                    }
                    else if (SEMC1 > SEMC5 && SEML2 > UBC5 && MAL2 < SEMC2 && MAL2 < SEMC3 && SEMC5 < UBC3 && LBC1 < UBC3)
                    {
                        return Trigger{7.8947, -7.8947, nullptr, nullptr, true};
                    }
                    else if ((SEMC1 < SEMC5 || SEML2 < UBC5) && MAL2 > SEMC1)
                    {
                        return Trigger{7.8994, 7.8994, StartRule_7_8994, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.8917, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 <= SEMC3)
                {
                    if (SEMC5 > UBC3 && MAL2 > SEMC1)
                    {
                        return Trigger{7.8993, 7.8993, nullptr, nullptr, true};
                    }
                    else if (LBC1 > UBC3 && MAL2 > SEMC1)
                    {
                        return Trigger{7.8992, 7.8992, StartRule_7_8992, nullptr, true};
                    }
                    else if (cParam.C5UB2_C5UB1 == -1)
                    {
                        if (MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < MAC1 && MAL2 > MAC2)
                        {
                            return Trigger{7.8946, -7.8946, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.8916, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (cParam.C5UB2_C5UB1 == 0)
                    {
                        if (SEMC3 > SEMC4 && SEMC4 < SEMC5 && MAL2 > UBC3)
                        {
                            return Trigger{7.8991, 7.8991, nullptr, nullptr, true};
                        }
                        else if (MAL2 > SEMC1 && MAL3 < SEMC1 && MAL2 > SEMC5 && SEMC2 > UBC2 && SEMC3 > SEMC4 && SEMC3 > SEMC5 && MAL2 < MAC1 && MAL2 < MAL1)
                        {
                            return Trigger{7.8945, -7.8945, nullptr, nullptr, true};
                        }
                        else if (MAL2 > SEMC1 && MAL3 > SEMC1 && MAL2 > SEMC5 && SEMC2 > UBC2 && SEMC3 > SEMC4 && SEMC3 > SEMC5)
                        {
                            return Trigger{7.8989, 7.8989, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.8915, 0, nullptr, nullptr, true};
                        }
                    }
                }
            }
            else
            {
                return Trigger{7.8914, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.88)
        {
            if (cParam.L2_C1_C5_Pattern == -1)
            {
                return Trigger{7.8849, -7.8849, nullptr, nullptr, true};
            }
            else if (SEMC5 < UBC5 && cParam.L2_C1_C5_Pattern != -1 && MAC1 > UBC5)
            {
                return Trigger{7.8899, 7.8899, nullptr, nullptr, true};
            }
            else if (SEMC5 < UBC5 && MAC1 < UBC5)
            {
                return Trigger{7.8848, -7.8848, nullptr, nullptr, true};
            }
            else if (SEMC2 < SEMC3 && SEMC2 < SEMC4)
            {
                return Trigger{7.8847, -7.8847, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC5 && MAL2 > SEMC1 && cParam.L2_C1_C5_Pattern == 0 && MAC1 > UBC5 && SEMC2 > SEMC3 && SEMC2 > SEMC4 && SEMC3 > SEMC4 && SEMC3 > SEMC5)
            {
                return Trigger{7.8898, 7.8898, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.8819, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.86)
        {
            if (MAC1 >= MAC2)
            {
                return Trigger{7.8699, 7.8699, nullptr, nullptr, true};
            }

            if (MAC1 < MAC2)
            {
                return Trigger{7.8649, -7.8649, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.84)
        {
            if (SEMC1 < MAC1 && SEMC2 > SEMC3 && cParam.C1LB1_reset == 0)
            {
                return Trigger{7.8499, 7.8499, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.8449, -7.8449, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.83)
        {
            if (LB2C1 > MAC2)
            {
                if ((SEMC2 < SEMC8 && MAL2 < SEMC8) || (SEMC1 > SEMC5 && SEMC1 > UBC1) || (SEMC1 < MAC1 && SEMC2 > UB2C1))
                {
                    return Trigger{7.8349, -7.8349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8319, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC5 > UBC13 && MAC8 > UBC21 && SEMC5 > MAC5 && SEMC8 > UBC8 && SEMC13 > UBC13 && SEMC21 > UBC21)
            {
                if ((SEMC5 < SEMC8 && SEMC2 > UBC1) || (SEMC1 < SEMC2 && SEMC2 < SEMC8 && SEMC3 > SEMC8) || (SEMC1 < MAC1 && SEMC2 > UB2C1))
                {
                    return Trigger{7.8348, -7.8348, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8318, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL1 > UBC2 && MAL1 > UBC3)
            {
                return Trigger{7.8347, -7.8347, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC2 && MAL2 > UBC3)
            {
                return Trigger{7.8346, -7.8346, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC13 && MAL2 > MAC3)
            {
                if (MAL2 < MAC2)
                {
                    return Trigger{7.8345, -7.8345, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8317, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= MAC2)
            {
                if (MAC1 > MAC2 && MAC1 > UBC5 && (MAL2 > MAC1 || MAL1 > MAC1))
                {
                    return Trigger{7.8399, 7.8399, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8316, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC2)
            {
                if (MAC1 >= MAC2)
                {
                    if ((LBC2 < UBC5 && SEMC2 > UBC3) || (MAL2 < SEMC13))
                    {
                        return Trigger{7.8344, -7.8344, nullptr, nullptr, true};
                    }
                    else if (MAL2 < UBC5)
                    {
                        return Trigger{7.8343, -7.8343, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.8315, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC1 < MAC2)
                {
                    if (MAL2 > MAC3 && MAL2 < UBC5 && SEMC2 > LBC2)
                    {
                        return Trigger{7.8342, -7.8342, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.8314, 0, nullptr, nullptr, true};
                    }
                }
            }
            else
            {
                return Trigger{7.8313, 0, nullptr, nullptr, true};
            }
        }



        if (basicTrigger == 7.77) { 
			
				

            if (C5_SEMTrend != -0.1)
            {
				if(SEMC5 >= MAC5)
				{
					if( (SEMC1 <= MAC1) || (SEMC1 > MAC1 && C1_SEMTrend != -0.1) )
					{
						if(pC1_UBLB2_Dir == 1)
            {
                return Trigger{7.7799, 7.7799, nullptr, nullptr, true};
            }
						else 
						{
							return Trigger{7.7749, -7.7749, nullptr, nullptr, true}; 
						}
					}
					else if(SEMC1 > MAC1 && C1_SEMTrend == -0.1)
					{
						return Trigger{7.7748, -7.7748, nullptr, nullptr, true};
					}
				}
				if(SEMC5 < MAC5)
				{
					if(MAL2 >= LBC5)
					{
						if(MAL2 <= MAC5)
						{
							return Trigger{7.7798, 7.7798, nullptr, nullptr, true};
						}
						else 
						{
							return Trigger{7.7719, 0, nullptr, nullptr, true}; 
						}
					}
					else if(MAL2 < LBC5)
					{
						return Trigger{7.7747, -7.7747, nullptr, nullptr, true};
					}
				}
            }
            else if (C5_SEMTrend == -0.1)
            {
				if(MAL2 >= UBC5)
            {
                if (SEMC8 > SEMC21 && SEMC5 > SEMC21 && MAC1 > UBC5 && MAL2 > UBC5 && SEMC5 > UBC5 && SEMC8 > UBC8)
                {
						if(MAL2 >= SEMC5)
						{
							return Trigger{7.7797, 7.7797, nullptr, nullptr, true};
						}
						else if(MAL2 < SEMC5)
						{
							if(SEMC1 < MAC1 && pC1_UBLB2_Dir == 1)
							{								
								return Trigger{7.7796, 7.7796, nullptr, nullptr, true};
							}
							else 
							{								
								return Trigger{7.7746, -7.7746, nullptr, nullptr, true};
							}
						}
					}
					else if (SEMC1 > MAC1 && SEMC8 < SEMC21 && SEMC5 < SEMC21)
					{
						return Trigger{7.7745, -7.7745, nullptr, nullptr, true};
					}
					else if( (SEMC1 > UBC1 || (SEMC2 > UBC2 && SEMC3 > UBC3) ) && SEMC8 < SEMC21 )
					{
						return Trigger{7.7744, -7.7744, nullptr, nullptr, true};
					}
					else if( SEMC1 > UBC1 && SEMC5 < UBC5 )
					{
						return Trigger{7.7743, -7.7743, nullptr, nullptr, true};
					}
					else
					{
						return Trigger{7.7718, 0, nullptr, nullptr, true};
					}
                }
				else if(MAL2 > MAC5 && MAL2 < UBC5)
				{
					if(SEMC5 > UBC5 && MAC1 < MAC4 && MAC1 < MAC3)
                {
						return Trigger{7.7795, 7.7795, nullptr, nullptr, true};
                }
					else if(MAL2 > MAC4)
                {
						return Trigger{7.7742, -7.7742, nullptr, nullptr, true};
                }
                else
                {
						return Trigger{7.7717, 0, nullptr, nullptr, true};
					}
				}
				else if(MAL2 <= MAC5 && MAL2 > LBC5)
				{
					if(MAC1 > MAC5)
					{
						if(MAL3 > LBC5 && SEMC1 > LBC5 && MAL1 > LBC5 && pC1_UBLB2_Dir == 1)
						{	
							return Trigger{7.7792, 7.7792, nullptr, nullptr, true};
						}
						else 
						{	
							return Trigger{7.7741, -7.7741, nullptr, nullptr, true};
						}
					}
					else if(MAC1 <= MAC5)
					{
						return Trigger{7.7739, -7.7739, nullptr, nullptr, true};
					}
				}
				else if(MAL2 <= LBC5)
				{
					return Trigger{7.7791, 7.7791, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.76)
        {
            if (SEMC8 < UBC8 && (C8_SEMTrend != -0.1 || SEMC8 < MAC8) && SEMC5 > SEMC8)
            {
                if (SEMC8 <= MAC8)
                {
                    if (SEMC5 <= MAC5)
                    {
                        if (MAL2 > SEMC5 && SEMC1 < UBC1)
                        {
                            return Trigger{7.7693, 7.7693, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7605, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 > MAC5)
                    {
                        if (MAL2 >= MAC5 && MAL2 >= SEMC5)
                        {
                            return Trigger{7.7692, 7.7692, StartRule_7_7692, nullptr, true};
                        }
                        else if (MAL2 < MAC5)
                        {
                            if (SEMC1 > SEMC2 || SEMC4 < MAC4 || MAL2 > SEMC3)
                            {
                                return Trigger{7.7691, 7.7691, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.7604, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                }
                else if (SEMC8 > MAC8)
                {
                    if (MAL2 >= UBC5)
                    {
                        if (SEMC5 > UBC5 && MAL2 > SEMC8 && SEMC8 < UBC8)
                        {
                            return Trigger{7.7689, 7.7689, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7603, 0, nullptr, nullptr, true};
                        }
                    }

                    if (MAL2 < UBC5)
                    {
                        if (MAL2 < SEMC5)
                        {
                            return Trigger{7.7644, -7.7644, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7602, 0, nullptr, nullptr, true};
                        }
                    }
                }
            }
            else if (MAL2 > SEMC21)
            {
                if (SEMC3 > SEMC5 && MAL2 > SEMC3 && MAL2 > SEMC5 && SEMC5 < MAC5)
                {
                    return Trigger{7.7699, 7.7699, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7619, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5)
            {
                if (SEMC3 > MAC3 && SEMC5 > SEMC8 && SEMC5 > SEMC13 && MAC1 > MAC3 && MAL2 > MAC5 && MAC1 > MAC5)
                {
                    return Trigger{7.7698, 7.7698, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7618, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 > UBC13 && SEMC8 < UBC8)
            {
                if (SEMC8 > MAC8)
                {
                    if (SEMC3 > SEMC5 && MAL2 > SEMC3 && MAL2 > SEMC5 && SEMC5 < MAC5 && SEMC3 < MAC3)
                    {
                        return Trigger{7.7697, 7.7697, nullptr, nullptr, true};
                    }
                    else if (SEMC3 <= SEMC5 && (MAL2 < SEMC3 || MAL2 < SEMC2 || MAL2 < SEMC1 || MAL2 < SEMC5))
                    {
                        return Trigger{7.7649, -7.7649, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7617, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 <= MAC8 && SEMC8 > LBC8)
                {
                    if (SEMC5 > LBC5)
                    {
                        return Trigger{7.7648, -7.7648, nullptr, nullptr, true};
                    }
                    else if (SEMC3 < SEMC5 && SEMC2 < SEMC3)
                    {
                        return Trigger{7.7647, -7.7647, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7616, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 <= LBC8)
                {
                    return Trigger{7.7615, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 > UBC8 && SEMC13 < UBC13)
            {
                if (SEMC5 > UBC5 && SEMC3 > MAC3 && SEMC5 > SEMC8 && SEMC8 > SEMC13 && MAC1 > MAC3)
                {
                    return Trigger{7.7696, 7.7696, nullptr, nullptr, true};
                }
                else if (SEMC8 > UBC8 && SEMC3 < MAC3 && SEMC4 < UBC8 && SEMC5 < UBC5 && SEMC5 < SEMC8 && SEMC13 < UBC8 && SEMC21 < UBC8)
                {
                    return Trigger{7.7646, -7.7646, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7614, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 < UBC13 && SEMC8 < UBC8)
            {
                if (SEMC8 < MAC8 && SEMC8 > LBC8)
                {
                    if (SEMC5 < LBC5)
                    {
                        if (SEMC3 < MAC3 && (MAL2 > SEMC3 || MAL2 > SEMC5 || SEMC2 > SEMC3 || SEMC3 > SEMC5))
                        {
                            return Trigger{7.7695, 7.7695, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7613, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC3 > MAC3 && SEMC5 < SEMC8 && MAL2 < SEMC3 && MAL2 < SEMC2 && MAL2 < SEMC1 && SEMC1 > UBC1)
                    {
                        return Trigger{7.7612, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7611, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 >= MAC8 && SEMC5 < UBC5)
                {
                    if (SEMC5 < MAC5 && SEMC8 > MAC5 && SEMC3 < SEMC5)
                    {
                        return Trigger{7.7645, -7.7645, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7609, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 < LBC8 && SEMC5 < LBC5)
                {
                    if (MAL2 > SEMC5 && MAL2 > SEMC8 && MAL2 > SEMC3 && SEMC2 > SEMC5)
                    {
                        return Trigger{7.7694, 7.7694, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7608, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.7607, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.7606, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.74)
        {
            if (SEMC13 > MAC13 && SEMC8 > LBC8)
            {
                if (SEMC5 < LBC5)
                {
                    if (SEMC4 < LBC4 && SEMC3 < LBC3 && SEMC2 < LBC2)
                    {
                        return Trigger{7.7499, 7.7499, StartRule_7_7499, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7419, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 >= LBC5)
                {
                    if (MAL1 > LB2C8 || MAL1 > LB2C13)
                    {
                        return Trigger{7.7498, 7.7498, nullptr, nullptr, true};
                    }
                    else if (MAL1 < LB2C8 && MAL1 < LB2C13)
                    {
                        return Trigger{7.7449, -7.7449, nullptr, StopRule_Negative_7_7449, true};
                    }
                    else
                    {
                        return Trigger{7.7418, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC13 < MAC13 && SEMC8 < LBC8)
            {
                return Trigger{7.7497, 7.7497, nullptr, nullptr, true};
            }
            else if ((SEMC13 < MAC13 && SEMC8 > LBC8) || (SEMC13 > MAC13 && SEMC8 < LBC8))
            {
                if (MAL1 < LB2C8 && MAL1 < LB2C13)
                {
                    return Trigger{7.7448, -7.7448, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7417, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.69)
        {
            if (MAC13 > MAC21)
            {
                return Trigger{7.6949, -7.6949, nullptr, nullptr, true};
            }
            else if (MAL2 < UB2C5 && MAL2 > MAC21 && SEMC2 > SEMC3 && MAL2 > SEMC4)
            {
                if (SEMC1 > SEMC3)
                {
                    return Trigger{7.6999, 7.6999, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6919, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > UB2C5)
            {
                return Trigger{7.6948, -7.6948, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC21)
            {
                return Trigger{7.6947, -7.6947, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC4)
            {
                return Trigger{7.6946, -7.6946, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6918, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.65)
        {
            if (MAL2 < MAC21)
            {
                if (C13_UBLB2_Dir == 1)
                {
                    if (SEMC2 > SEMC5 && SEMC3 > SEMC5)
                    {
                        if (SEMC2 < MAC2)
                        {
                            return Trigger{7.6599, 7.6599, StartRule_7_6599, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6519, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 > SEMC8 && (SEMC2 > SEMC8 || SEMC3 > SEMC8 || SEMC2 > SEMC5 || SEMC3 > SEMC5) && (MAL2 > SEMC5 || MAL2 > SEMC8))
                    {
                        if (SEMC2 < MAC2)
                        {
                            return Trigger{7.6584, 7.6584, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6506, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < SEMC5 && MAL2 < LBC5 && MAL3 > LB2C8 && MAL3 > LB2C13 && MAL2 > LB2C8 && MAL2 > LB2C13 && MAL1 > LB2C8 && MAL1 > LB2C13 && SEMC5 < SEMC8)
                    {
                        return Trigger{7.6549, -7.6549, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC5 && MAL2 < LBC5 && SEMC5 < SEMC8 && SEMC4 < SEMC5 && SEMC3 < SEMC4 && SEMC2 < SEMC3 && (MAL2 > LB2C8 || MAL2 > LB2C13) && (MAL1 > LB2C8 || MAL1 > LB2C13))
                    {
                        return Trigger{7.6545, -7.6545, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6518, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.6517, 0, nullptr, nullptr, true};
                }
            }
            else if (C13_UBLB2_Dir == 1)
            {
                if (MAL2 < LBC5)
                {
                    if (SEMC2 > SEMC5 || SEMC3 > SEMC5)
                    {
                        return Trigger{7.6598, 7.6598, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6597, 7.6597, StartRule_7_6597, nullptr, true};
                    }
                }
                else if (MAL2 < LBC8 || MAL2 < LBC13)
                {
                    if (SEMC2 > SEMC5 && SEMC3 > SEMC5 && (SEMC2 > SEMC8 || SEMC3 > SEMC8) && (MAL2 > MAC3 || MAL2 > MAC2 || MAL2 > MAC1) && MAL2 > SEMC5)
                    {
                        return Trigger{7.6596, 7.6596, nullptr, nullptr, true};
                    }
                    else if (SEMC5 > MAC5 && SEMC5 < UBC5 && (MAL2 > SEMC1 || MAL2 > SEMC2))
                    {
                        return Trigger{7.6595, 7.6595, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6516, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 >= LBC5)
                {
                    if (MAL2 > MAC5 && MAL2 > MAC8 && MAL2 > MAC13)
                    {
                        if (MAL2 > UBC5)
                        {
                            if (SEMC5 > MAC5 && MAL2 > SEMC5 && MAL2 > MAC1 && SEMC1 > MAC1 && MAL1 > MAC1 && MAL2 < UB2C13 && MAL2 < UB2C8)
                            {
                                return Trigger{7.6594, 7.6594, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.6515, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 <= UBC5)
                        {
                            if (MAL2 > MAC5 && MAL2 > MAC8 && MAL2 > SEMC5)
                            {
                                return Trigger{7.6593, 7.6593, StartRule_7_6593, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.6514, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                    else if (MAL2 > MAC5 && MAL2 > MAC8)
                    {
                        if (MAL2 > SEMC5)
                        {
                            return Trigger{7.6592, 7.6592, StartRule_7_6592, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6513, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 > MAC5)
                    {
                        if (SEMC5 > MAC5 && MAL2 > SEMC5)
                        {
                            return Trigger{7.6591, 7.6591, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6512, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 <= MAC5)
                    {
                        if (SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && MAL2 > SEMC5 && MAL2 > SEMC3 && SEMC2 > SEMC3)
                        {
                            return Trigger{7.6589, 7.6589, nullptr, nullptr, true};
                        }
                        else if (SEMC5 > MAC5 && SEMC5 < UBC5 && (MAL2 > SEMC3 || MAL2 > SEMC2))
                        {
                            return Trigger{7.6588, 7.6588, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6511, 0, nullptr, nullptr, true};
                        }
                    }
                }
            }
            else if (C13_UBLB1_Dir == 1)
            {
                if (SEMC5 < MAC13 && SEMC8 < MAC13 && MAC1 < MAC13 && SEMC5 > SEMC8 && (MAL2 > SEMC8 || MAL2 > SEMC5))
                {
                    return Trigger{7.6587, 7.6587, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC13)
                {
                    return Trigger{7.6548, -7.6548, StartRule_7_6548, nullptr, true};
                }
                else if (MAL2 < MAC13)
                {
                    return Trigger{7.6547, -7.6547, StartRule_7_6547, nullptr, true};
                }
                else
                {
                    return Trigger{7.6509, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5)
            {
                if ((MAL2 > MAC5 || MAL2 > MAC8) && (SEMC5 > SEMC13 || SEMC5 > SEMC8) && (MAL2 > SEMC13 || MAL2 > SEMC5))
                {
                    return Trigger{7.6586, 7.6586, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6508, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5 && MAL2 > SEMC5 && MAL2 < UB2C13 && MAL2 < UB2C8 && SEMC1 > MAC1)
            {
                return Trigger{7.6585, 7.6585, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5 && C5_SEMTrend == -0.1 && MAL2 < SEMC5 && MAL2 < SEMC3)
            {
                return Trigger{7.6546, -7.6546, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6507, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.63)
        {
            if (MAL2 > UBC5)
            {
                if (SEMC5 > UBC5)
                {
                    if (MAL2 < SEMC5 && MAL2 < SEMC3 && MAL2 < SEMC2 && MAL2 < MAC1 && MAL2 > UBC5)
                    {
                        return Trigger{7.6349, -7.6349, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6319, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 >= MAC5)
                {
                    if (SEMC1 >= MAC1)
                    {
                        if (MAL2 > MAC1 && MAL1 > MAC1 && SEMC2 > SEMC3 && SEMC2 >= MAC2)
                        {
                            return Trigger{7.6399, 7.6399, StartRule_7_6399, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6318, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC1 < MAC1)
                    {
                        return Trigger{7.6348, -7.6348, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6317, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 < MAC5 && MAL2 < SEMC1 && MAL2 < SEMC2 && (SEMC1 > UBC1 || SEMC2 > UBC1))
                {
                    return Trigger{7.6347, -7.6347, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6316, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > MAC5)
            {
                if (SEMC5 >= MAC5)
                {
                    return Trigger{7.6398, 7.6398, nullptr, nullptr, true};
                }
                else if (SEMC5 < MAC5)
                {
                    if (SEMC1 < MAC1)
                    {
                        return Trigger{7.6397, 7.6397, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC2)
                    {
                        return Trigger{7.6346, -7.6346, nullptr, nullptr, true};
                    }
                    else if (SEML1 > UBC1 && SEML2 > UBC1 && SEMC1 > UBC1)
                    {
                        return Trigger{7.6345, -7.6345, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6315, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.6314, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < LBC5)
            {
                if (SEMC5 >= LBC5)
                {
                    return Trigger{7.6396, 7.6396, nullptr, nullptr, true};
                }
                else if (SEMC5 < LBC5)
                {
                    if (MAC21 > MAC34 && MAC21 > MAC89)
                    {
                        if (MAL2 > SEMC13 || SEMC5 > SEMC13)
                        {
                            return Trigger{7.6395, 7.6395, StartRule_7_6395, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6313, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC21 < MAC34 && MAC21 < MAC89)
                    {
                        return Trigger{7.6394, 7.6394, nullptr, nullptr, true};
                    }
                    else if ((MAC21 < MAC34 && MAC21 > MAC89) || (MAC21 > MAC34 && MAC21 < MAC89))
                    {
                        if (SEMC21 <= LBC13)
                        {
                            return Trigger{7.6393, 7.6393, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6344, -7.6344, nullptr, nullptr, true};
                        }
                    }
                }
            }
            else if (MAL2 <= MAC5 && MAL2 >= LBC5)
            {
                if (SEMC5 < SEMC21)
                {
                    if (SEMC1 < LBC5 || MAL1 < LBC5)
                    {
                        if (MAL2 > SEMC5 && MAL2 > SEMC1)
                        {
                            return Trigger{7.6392, 7.6392, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.6312, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{7.6343, -7.6343, nullptr, nullptr, true};
                    }
                }

                if (SEMC5 >= SEMC21)
                {
                    if (MAL2 > SEMC21 && MAL2 > SEMC1)
                    {
                        return Trigger{7.6391, 7.6391, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.6342, -7.6342, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 7.62)
        {
            if (MAL2 < SEMC13 && MAL2 < LBC5 && MAL2 < MAC1)
            {
                return Trigger{7.6249, -7.6249, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.61)
        {
            if (C21_UBLB2_Dir == 1)
            {
                if (MAL2 < MAC3)
                {
                    return Trigger{7.6149, -7.6149, nullptr, nullptr, true};
                }
                else if (MAL2 >= MAC3)
                {
                    return Trigger{7.6148, -7.6148, StartRule_7_6148, nullptr, true};
                }
            }
            else if (SEMC5 > SEMC13)
            {
                return Trigger{7.6199, 7.6199, StartRule_7_6199, nullptr, true};
            }
            else if (MAL2 < MAC3)
            {
                return Trigger{7.6147, -7.6147, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6119, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.59)
        {
            return Trigger{7.5949, -7.5949, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.58)
        {
            return Trigger{7.5849, -7.5849, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.57)
        {
            if (MAC1 < LB2C13 && MAC1 < LB2C8)
            {
                return Trigger{7.5719, 0, nullptr, nullptr, true};
            }
            else if (MAC1 < LB2C13 && MAC1 > LB2C8)
            {
                return Trigger{7.5719, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > LB2C13 && MAC1 < LB2C8)
            {
                return Trigger{7.5719, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.55)
        {
            if (C21_UBLB2_Dir == -1 && C21_UBLB1_Dir == 1)
            {
                return Trigger{7.5549, -7.5549, nullptr, nullptr, true};
            }
            else if (SEMC13 < LBC13)
            {
                if (SEMC5 < SEMC13 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && MAC2 < LBC8 && SEMC3 < MAC3 && SEMC2 < MAC2)
                {
                    return Trigger{7.5599, 7.5599, StartRule_7_5599, nullptr, true};
                }
                else
                {
                    return Trigger{7.5519, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < SEMC13 && MAC2 < LBC8 && SEMC3 < MAC3 && SEMC2 < MAC2)
            {
                return Trigger{7.5598, 7.5598, StartRule_7_5598, nullptr, true};
            }
            else if (MAC2 > LBC8 && MAL2 < MAL1 && MAL2 < SEMC3 && MAL2 < SEMC5)
            {
                return Trigger{7.5548, -7.5548, nullptr, nullptr, true};
            }
            else if (SEMC2 > MAC2 && SEMC1 < MAC1 && MAL2 < MAL1 && MAL2 < SEMC2)
            {
                return Trigger{7.5547, -7.5547, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.5518, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.54) { 

				
				

			if (MAL1 < LB2C4 && MAL2 < LB2C4 && MAL3 < LB2C4)
        {
				return Trigger{7.5499, 7.5499, nullptr, nullptr, true};
                }
			else if (SEMC5 < LB2C2 )
			{
				if(SEMC3 < LB2C2)
                {
                    return Trigger{7.5449, -7.5449, nullptr, nullptr, true};
                }
				else 
				{
					return Trigger{7.5498, 7.5498, nullptr, nullptr, true};
				}
            }
			else if (SEMC4 < LB2C8 && SEMC3 < LB2C8 && SEMC2 < LB2C8 
			&& SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC5 < LBC3)
			{
				return Trigger{7.5497, 7.5497, nullptr, nullptr, true};
			}
			else if ( (MAL2 < LB2C5 || MAL1 < LB2C5) && MAL2 < LB2C8 )
			{
				if(MAL2 < LB2C13)
            {
					if(MAC2 > LBC5  && MAC2 < LBC13 && MAC2 < MAC3
					&& MAC3 < MAC4 && MAC4 < MAC5 && MAC5 < MAC8 && MAC8 < MAC13 && MAC13 < MAC21 
					&& MAL1 < LB2C8 && MAL1 < LB2C13
					&& SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC3 < SEMC4 && SEMC4 < SEMC5
					&& (SEMC13 < LBC13 || SEMC21 < LBC21) )
                {
						return Trigger{7.5496, 7.5496, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5448, -7.5448, nullptr, nullptr, true};
                }
            }
				else 
                {
                    return Trigger{7.5447, -7.5447, nullptr, nullptr, true};
                }
			}
			else if (SEMC13 < LBC8 || SEMC21 < LBC8)
			{
				if(SEMC13 < LBC8)
				{
					if(MAL2 < MAC1)
					{
						if(SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC1 < MAC1
						&& (MAL2 > SEMC2 || MAL2 > SEMC3) ) 
						{
							return Trigger{7.5495, 7.5495, nullptr, nullptr, true};
						}
						else 
                {
                    return Trigger{7.5446, -7.5446, nullptr, nullptr, true};
                }
					}
					else if(MAL2 >= MAC1)
                {
						if(MAC1 > MAC2 && MAL1 > MAC1) 
                    {
							if( (SEMC2 > SEMC3 || SEMC3 > SEMC5) 
							&& MAL2 > SEMC2 && MAL2 > LBC5
							&& (MAL2 > SEMC21 && MAL2 > SEMC13) )
                    {
								return Trigger{7.5494, 7.5494, nullptr, nullptr, true};
                    }
							else if( MAL2 < SEMC8 && (MAL2 < SEMC2 || MAL2 < MAL1) )
                    {
                        return Trigger{7.5445, -7.5445, nullptr, nullptr, true};
                    }
                    else
                    {
								return Trigger{7.5419, 0, nullptr, nullptr, true};
                    }
                }
						else if(SEMC2 < MAC2 && SEMC3 < LBC3 && C1_SEMTrend != -0.1 
						&& (SEMC2 > SEMC3 || SEMC3 > SEMC5) )
                {
							return Trigger{7.5493, 7.5493, nullptr, nullptr, true};
                        }
						else 
                        {
                            return Trigger{7.5444, -7.5444, nullptr, nullptr, true};
                        }
                        }
                    }
				else if(SEMC13 > LBC8 && SEMC21 < LBC8)
                    {
                        return Trigger{7.5443, -7.5443, nullptr, nullptr, true};
                    }
				else 
				{
					return Trigger{7.5418, 0, nullptr, nullptr, true};
				}
			}
			else if (MAC1 > MAC3)
			{
				return Trigger{7.5492, 7.5492, StartRule_7_5492, nullptr, true}; 
			}
			else if (MAC1 > MAC2)
                    {
				return Trigger{7.5491, 7.5491, StartRule_7_5491, nullptr, true}; 
                    }
			else if (MAC1 < MAC2 && MAC2 < MAC3)
			{
				if (SEMC5 < LB2C21 && SEMC5 < LB2C13)
				{
					if(MAL1 < LB2C8 || MAL2 < LB2C8 || MAL3 < LB2C8)
					{
						return Trigger{7.5489, 7.5489, nullptr, nullptr, true};
                }
                else
                {
						return Trigger{7.5417, 0, nullptr, nullptr, true};
					}
				}
				else if (MAL2 > LBC2)
				{
					if(SEMC2 < MAC2 && SEMC3 < LBC3 && C1_SEMTrend != -0.1 && MAC1 > LBC3
					&& SEMC1 > MAC1 && MAL1 > MAC1 && MAL2 > MAC1 && SEMC1 < UBC1
					&& (SEMC2 > SEMC3 || SEMC3 > SEMC5) )
					{
						return Trigger{7.5487, 7.5487, nullptr, nullptr, true};
					}
					else
					{
						return Trigger{7.5442, -7.5442, nullptr, nullptr, true};
					}
				}
				else if (MAL2 <= LBC2)
				{
					return Trigger{7.5416, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.53)
        {
            if (SEMC8 < LBC8)
            {
                if (MAC1 < LB2C21)
                {
                    return Trigger{7.5319, 0, nullptr, nullptr, true};
                }
                else if (SEMC8 < LB2C13 && SEMC5 < LB2C13)
                {
                    return Trigger{7.5318, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 > SEMC8)
                {
                    return Trigger{7.5317, 0, nullptr, nullptr, true};
                }
                else if (MAC1 < LB2C13 && SEMC2 < SEMC8 && SEMC3 < SEMC8 && SEMC3 < SEMC5)
                {
                    return Trigger{7.5349, -7.5349, nullptr, nullptr, true};
                }
                else if (MAC1 > LB2C13 && SEMC2 < SEMC8 && SEMC3 < SEMC8)
                {
                    return Trigger{7.5348, -7.5348, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && SEMC1 < SEMC2)
                {
                    return Trigger{7.5347, -7.5347, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5316, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 > LBC8 && SEMC8 < MAC8)
            {
                if (SEMC8 > SEMC13)
                {
                    if (MAL2 < MAC8 && MAC1 < MAC8)
                    {
                        if (MAL2 < LBC8 && MAL2 < LBC5)
                        {
                            return Trigger{7.5399, 7.5399, StartRule_7_5399, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.5315, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 > UBC5)
                    {
                        if (SEMC1 < UBC1 && MAL2 > SEMC5 && MAL2 > MAC13)
                        {
                            return Trigger{7.5398, 7.5398, nullptr, nullptr, true};
                        }
                        else if (MAL2 < UBC5 && SEMC1 < MAC1 && SEMC1 > SEMC5 && MAL2 > MAC13)
                        {
                            return Trigger{7.5397, 7.5397, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > UBC1 && MAL2 < SEMC1)
                        {
                            return Trigger{7.5346, -7.5346, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < UBC1 && SEMC1 > MAC1 && MAL2 < SEMC1 && MAL2 < SEMC5 && MAL2 < MAC13 && MAL2 < SEMC21)
                        {
                            return Trigger{7.5345, -7.5345, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.5314, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 > MAC5 && SEMC5 < UBC5)
                    {
                        if (MAL2 > UBC5 && MAL2 < SEMC21)
                        {
                            return Trigger{7.5344, -7.5344, nullptr, nullptr, true};
                        }
                        else if (MAL2 < UBC5 && SEMC1 < MAC1 && SEMC1 > SEMC5)
                        {
                            return Trigger{7.5396, 7.5396, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.5313, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{7.5312, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 >= SEMC8)
                {
                    if (SEMC5 > UBC5)
                    {
                        if (SEMC1 < UBC1)
                        {
                            return Trigger{7.5395, 7.5395, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.5343, -7.5343, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC1 > UBC1)
                    {
                        return Trigger{7.5342, -7.5342, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.5311, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 < SEMC8)
                {
                    return Trigger{7.5341, -7.5341, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5309, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 > MAC8)
            {
                if (SEMC8 > SEMC13)
                {
                    if ((MAL2 < LBC5 || MAL2 < SEMC13) && SEMC5 > MAC5)
                    {
                        return Trigger{7.5394, 7.5394, nullptr, nullptr, true};
                    }
                    else if (MAL2 > UBC5 && MAL2 > SEMC8 && SEMC5 > UBC5 && MAL2 < SEMC13)
                    {
                        return Trigger{7.5393, 7.5393, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.5308, 0, nullptr, nullptr, true};
                    }
                }
            }
            else
            {
                return Trigger{7.5307, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.52)
        {
            if (MAC21 < MAC89 && MAC13 > MAC89 && SEMC21 < MAC13)
            {
                if (SEMC5 < LB2C13 && MAC1 < LB2C13)
                {
                    return Trigger{7.5298, 7.5298, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5219, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < LB2C13)
            {
                if (SEMC5 < LB2C13)
                {
                    return Trigger{7.5299, 7.5299, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC13)
                {
                    return Trigger{7.5249, -7.5249, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5218, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < LB2C13 && SEMC5 < LB2C21)
            {
                if (MAL2 < SEMC13)
                {
                    return Trigger{7.5248, -7.5248, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.5217, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.5247, -7.5247, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.51)
        {
            if ((SEMC2 > SEMC5 && SEMC3 > SEMC5) && (SEMC2 > SEMC8 || SEMC3 > SEMC8))
            {
                return Trigger{7.5199, 7.5199, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC1 && MAL1 > MAC1 && (SEMC2 > SEMC5 || SEMC3 > SEMC5 || SEMC1 > SEMC8))
            {
                return Trigger{7.5198, 7.5198, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.5119, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.49)
        {
            if (MAL2 < SEMC5 && MAL2 < SEMC8)
            {
                return Trigger{7.4945, -7.4945, nullptr, nullptr, true};
            }
            else if (MAL2 < LBC5 || MAL2 < LBC8)
            {
                if (SEMC1 < MAC1 || C1_SEMTrend != -0.1)
                {
                    return Trigger{7.4999, 7.4999, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4919, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > UBC5 || MAL2 > UBC8)
            {
                if (SEMC5 > MAC5)
                {
                    if (SEMC1 <= UBC1)
                    {
                        return Trigger{7.4998, 7.4998, nullptr, nullptr, true};
                    }

                    if (SEMC1 > UBC1)
                    {
                        return Trigger{7.4949, -7.4949, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 > UBC1 && MAL2 < SEMC1)
                {
                    return Trigger{7.4948, -7.4948, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4918, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC2 > SEMC5 || SEMC3 > SEMC5)
            {
                if (SEMC1 < MAC1)
                {
                    return Trigger{7.4997, 7.4997, StartRule_7_4997, nullptr, true};
                }
                else if (SEMC1 > UBC1 && MAL2 < SEMC1)
                {
                    return Trigger{7.4947, -7.4947, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4917, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > UBC1 && MAL2 < SEMC1)
            {
                return Trigger{7.4946, -7.4946, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.4916, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.48)
        {
            if (MAL2 > MAC1 && MAL2 > MAL1 && MAL1 > MAC1 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC5 && SEMC8 > SEMC13)
            {
                return Trigger{7.4899, 7.4899, nullptr, nullptr, true};
            }
            else if (SEMC8 < SEMC13 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC5))
            {
                return Trigger{7.4849, -7.4849, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1 && MAL1 < MAC1 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC5))
            {
                return Trigger{7.4848, -7.4848, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC5)
            {
                return Trigger{7.4847, -7.4847, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.4819, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.47)
        {
            if (MAL2 >= SEMC21)
            {
                if (MAL2 < MAC21)
                {
                    if (MAL2 > MAC5 && MAL2 > MAC8 && MAL2 > SEMC5)
                    {
                        return Trigger{7.4799, 7.4799, nullptr, nullptr, true};
                    }
                    else if (MAL2 > MAC5 && MAL2 > MAC8 && MAL2 <= SEMC5)
                    {
                        if (SEMC1 < MAC1)
                        {
                            return Trigger{7.4798, 7.4798, StartRule_7_4798, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.4719, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < MAC8 && MAL2 < SEMC2)
                    {
                        return Trigger{7.4749, -7.4749, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4718, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > MAC21 && MAL2 > MAC13 && MAL2 > UBC5 && MAL2 < SEMC2)
                {
                    return Trigger{7.4748, -7.4748, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4717, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < SEMC21 && MAL2 > LBC21)
            {
                if (SEMC2 < LBC21 && MAL2 > SEMC2)
                {
                    return Trigger{7.4797, 7.4797, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC8 && MAL2 > MAC5)
                {
                    if (SEMC3 > SEMC5)
                    {
                        return Trigger{7.4796, 7.4796, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4716, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > LBC21 && MAL1 > LBC21 && MAC1 > LBC21 && SEMC2 > LBC21 && SEMC3 > LBC21)
                {
                    return Trigger{7.4747, -7.4747, nullptr, nullptr, true};
                }
                else if (MAL2 > LBC21 && MAL1 > LBC21 && MAL2 > MAC5 && MAL2 < MAC8 && SEMC2 > LBC21 && SEMC1 > UBC1)
                {
                    return Trigger{7.4746, -7.4746, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4715, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < SEMC21 && MAL2 <= LBC21)
            {
                if (SEMC5 <= MAC5)
                {
                    if (MAL2 <= MAC5)
                    {
                        if (SEMC5 <= LBC5)
                        {
                            if (MAL2 > SEMC3 && MAL2 > SEMC5)
                            {
                                return Trigger{7.4795, 7.4795, nullptr, nullptr, true};
                            }
                            else if (MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC5)
                            {
                                return Trigger{7.4745, -7.4745, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.4714, 0, nullptr, nullptr, true};
                            }
                        }

                        if (SEMC5 > LBC5)
                        {
                            if (SEMC3 > SEMC5)
                            {
                                return Trigger{7.4794, 7.4794, nullptr, nullptr, true};
                            }
                            else if (MAL2 > MAC1 && MAL2 > MAL1)
                            {
                                if (SEML2 < UBC1 && SEML1 < UBC1)
                                {
                                    return Trigger{7.4793, 7.4793, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{7.4713, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAC1 && MAL1 < MAC1 && SEMC3 < SEMC5 && SEML2 < MAC5)
                            {
                                return Trigger{7.4744, -7.4744, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.4712, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                    else
                    {
                        return Trigger{7.4743, -7.4743, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 > MAC5)
                {
                    if (SEMC3 > SEMC5)
                    {
                        return Trigger{7.4792, 7.4792, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4742, -7.4742, nullptr, nullptr, true};
                    }
                }
            }
            else
            {
                return Trigger{7.4711, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.46)
        {
            if (SEMC1 > MAC1)
            {
                return Trigger{7.4649, -7.4649, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC21 || MAL1 > MAC21 || MAC1 > MAC21)
            {
                if (MAC1 > MAC21)
                {
                    return Trigger{7.4648, -7.4648, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4619, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < SEMC13)
            {
                if (SEMC8 >= SEMC21)
                {
                    if (SEMC1 < SEMC13 && SEMC2 < SEMC13 && SEMC3 < SEMC13)
                    {
                        return Trigger{7.4699, 7.4699, StartRule_7_4699, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4647, -7.4647, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 < SEMC21)
                {
                    if (MAL2 < SEMC5 && MAL2 < SEMC8 && (MAL2 < SEMC2 || MAL2 < SEMC3))
                    {
                        return Trigger{7.4646, -7.4646, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4618, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC8 < SEMC13 && SEMC8 > SEMC21 && SEMC5 > MAC5 && MAL2 > MAC8 && MAL2 > MAC5)
            {
                return Trigger{7.4698, 7.4698, StartRule_7_4698, nullptr, true};
            }
            else if (SEMC8 > UBC8 && SEMC5 > UBC5 && (MAC1 > UBC8 || MAC1 > UBC5 || MAC1 > MAC3))
            {
                return Trigger{7.4697, 7.4697, nullptr, nullptr, true};
            }
            else if (SEMC5 > MAC5 && SEMC8 < UBC8 && SEMC5 < UBC5 && C5_SEMTrend != -0.1 && C8_SEMTrend != -0.1 && MAL2 > SEMC5 && MAL2 > SEMC8)
            {
                return Trigger{7.4696, 7.4696, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1 && MAL1 < MAC1 && ((MAL2 < SEMC3 && MAL2 < SEMC5) || (MAL2 < SEMC2 && MAL2 < SEMC3)))
            {
                return Trigger{7.4645, -7.4645, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC3 && SEMC5 > MAC5 && SEMC3 < SEMC5)
            {
                return Trigger{7.4644, -7.4644, nullptr, nullptr, true};
            }
            else if ((MAL2 < MAC1 || MAL1 < MAC1) && ((MAL2 < SEMC3 && MAL2 < SEMC5) || (MAL2 < SEMC2 && MAL2 < SEMC3)))
            {
                return Trigger{7.4643, -7.4643, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.4617, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.45)
        {
            if (SEMC13 < LBC13)
            {
                return Trigger{7.4549, -7.4549, nullptr, nullptr, true};
            }
            else if (SEMC13 >= MAC13)
            {
                if (MAL2 >= MAC1)
                {
                    if (SEMC1 > SEMC2 || MAL2 > SEMC2)
                    {
                        return Trigger{7.4599, 7.4599, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4519, 0, nullptr, nullptr, true};
                    }
                }

                if (MAL2 < MAC1)
                {
                    if (SEMC2 < MAC2 && SEMC3 < MAC3 && (SEMC2 < SEMC13 || SEMC3 < SEMC13))
                    {
                        return Trigger{7.4598, 7.4598, nullptr, nullptr, true};
                    }
                    else if (SEMC2 > MAC2)
                    {
                        return Trigger{7.4548, -7.4548, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.4518, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAL2 > MAC21 && MAL2 < MAC5 && SEMC5 > MAC5 && MAL2 < SEMC3 && MAL2 < SEMC5)
            {
                return Trigger{7.4547, -7.4547, StartRule_7_4547, nullptr, true};
            }
            else if (MAL2 > MAC21 && MAL2 > MAC5 && MAL2 < UBC5 && SEMC5 > UBC5 && SEMC3 < SEMC5 && MAL2 < SEMC3 && MAL2 < SEMC5)
            {
                return Trigger{7.4546, -7.4546, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.4545, -7.4545, StartRule_7_4545, nullptr, true};
            }
        }

        if (basicTrigger == 7.44)
        {
            if (MAL2 < SEMC21 && MAL2 <= LB2C21)
            {
                if ((SEMC1 < MAC1 || C1_SEMTrend != -0.1) && MAL2 > MAC1)
                {
                    return Trigger{7.4499, 7.4499, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC1 && MAL2 < SEMC4 && MAL2 < SEMC5)
                {
                    if (MAL2 <= MAL1)
                    {
                        return Trigger{7.4449, -7.4449, nullptr, nullptr, true};
                    }
                    else if (MAL2 > MAL1)
                    {
                        return Trigger{7.4448, -7.4448, StartRule_7_4448, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.4419, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.4418, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.43)
        {
            if (SEMC13 < LBC8 || (MAL2 < LB2C13 && MAL2 < LB2C21))
            {
                return Trigger{7.4349, -7.4349, nullptr, nullptr, true};
            }
            else if (MAL2 > SEMC1 && SEMC1 < MAC1 && MAL2 > LB2C13 && MAL2 > LB2C21 && SEMC13 > LBC8 && MAL2 > SEMC5)
            {
                return Trigger{7.4399, 7.4399, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.4319, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.42)
        {
            if (MAL2 > MAC1 && MAL1 > MAC1 && SEML2 > MAC1 && SEML1 > MAC1 && SEMC1 > MAC1)
            {
                return Trigger{7.4299, 7.4299, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC8 && SEMC5 > SEMC13 && SEMC3 > SEMC5)
            {
                return Trigger{7.4298, 7.4298, nullptr, nullptr, true};
            }
            else if (MAC21 < MAC89)
            {
                return Trigger{7.4249, -7.4249, nullptr, nullptr, true};
            }
            else if (SEMC5 < LB2C21 && SEMC5 < LB2C13 && SEMC3 < LB2C21 && SEMC3 < LB2C13 && SEMC2 < LB2C21 && SEMC2 < LB2C13 && MAL2 < LB2C21 && MAL2 < LB2C13)
            {
                return Trigger{7.4297, 7.4297, nullptr, nullptr, true};
            }
            else if (SEMC5 < LB2C21)
            {
                return Trigger{7.4248, -7.4248, StartRule_7_4248, nullptr, true};
            }
            else
            {
                return Trigger{7.4247, -7.4247, StartRule_7_4247, nullptr, true};
            }
        }

        if (basicTrigger == 7.41)
        { 

            
            
            

            if (SEMC13 > MAC5 || SEMC13 > MAC8 || SEMC13 > MAC13)
            {
                if (MAL2 < SEMC13)
                {
                    return Trigger{7.4149, -7.4149, nullptr, nullptr, true};
                }
                else if (MAL2 >= SEMC13)
                {
                    return Trigger{7.4199, 7.4199, nullptr, nullptr, true};
                }
            }
            else if (SEMC21 <= LBC13)
            {
                if (SEMC3 < MAC3 && MAC1 > LBC89
                    && (SEMC5 < MAC5 || SEMC8 < MAC8))
                {
                    return Trigger{7.4198, 7.4198, nullptr, nullptr, true};
                }
                else if (SEMC3 > UBC3 && MAL2 < UBC5
                    && SEMC2 < SEMC3
                    && MAL2 < SEMC3 && MAL2 < SEMC5)
                {
                    return Trigger{7.4148, -7.4148, nullptr, nullptr, true};
                }
                else if (SEMC5 > MAC5 && SEMC8 > MAC8
                && SEMC3 < MAC3
                && MAL2 < SEMC5 && MAL2 < SEMC8)
                {
                    return Trigger{7.4147, -7.4147, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4119, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC21 > LBC13)
            {
                if (SEMC13 < LB2C21 && SEMC2 > MAC2 && SEMC3 > MAC3
                    && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC21)
                {
                    return Trigger{7.4146, -7.4146, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC5 && SEMC5 > LBC5
                    && (SEMC3 > LBC5 || SEMC4 > LBC5))
                {
                    return Trigger{7.4145, -7.4145, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC89)
                {
                    return Trigger{7.4144, -7.4144, nullptr, nullptr, true};
                }
                else if (SEMC3 < MAC3 && SEMC2 < MAC2
                    && SEMC8 > LBC8 && SEMC13 < LBC13 && SEMC5 > LBC8
                    && (SEMC5 > MAC5 || SEMC8 > MAC8))
                {
                    return Trigger{7.4197, 7.4197, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.4118, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.36)
        {
            if (SEMC8 < UBC5 && SEMC8 > UBC8)
            {
                if (C8_UBLB2_Dir == 1)
                {
                    return Trigger{7.3699, 7.3699, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC4 && MAL2 < SEMC5 && MAL2 < SEMC8 && MAC1 < UBC8 && MAC1 < UBC5 && SEMC4 > MAC3 && SEMC4 > MAC4)
                {
                    return Trigger{7.3649, -7.3649, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC5 && MAL2 < SEMC8 && MAC1 < UBC8 && MAC1 < UBC5 && (SEMC4 < MAC3 || SEMC4 < MAC4))
                {
                    return Trigger{7.3648, -7.3648, StartRule_7_3648, nullptr, true};
                }
                else
                {
                    return Trigger{7.3619, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < UBC5 && SEMC8 < UBC8)
            {
                if (SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC3 < SEMC4)
                {
                    return Trigger{7.3647, -7.3647, nullptr, nullptr, true};
                }
                else if (C5_SEMTrend != -0.1)
                {
                    return Trigger{7.3618, 0, nullptr, nullptr, true};
                }
                else if (C5_UBLB2_Dir == 1)
                {
                    if (MAL2 < MAC3 && MAL2 > MAC5 && (MAL2 > SEMC1 || MAL2 > SEMC2))
                    {
                        return Trigger{7.3698, 7.3698, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3617, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < MAC3 && (SEMC2 < MAC2 || C2_SEMTrend != -0.1) && MAL2 > LBC3 && (MAL2 > SEMC3 || MAL2 > SEMC2))
                {
                    return Trigger{7.3697, 7.3697, nullptr, nullptr, true};
                }
                else if (SEMC3 < MAC3 && SEMC2 < MAC2 && MAL2 < LBC3 && MAL2 < SEMC3)
                {
                    return Trigger{7.3646, -7.3646, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.3616, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.3615, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.35)
        {
            if (SEMC8 >= UBC8)
            {
                if (MAC2 > UBC8)
                {
                    if (SEMC5 > maximum(UB2C13, UB2C21) && SEMC5 > SEMC8)
                    {
                        return Trigger{7.3549, -7.3549, nullptr, nullptr, true};
                    }
                    else if (SEMC5 > SEMC8)
                    {
                        if (MAC1 > MAC5 && MAC2 > MAC3)
                        {
                            return Trigger{7.3599, 7.3599, StartRule_7_3599, nullptr, true};
                        }
                        else if (MAC2 < MAC3 && MAL2 < SEMC2)
                        {
                            return Trigger{7.3548, -7.3548, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.3519, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 > LBC2)
                    {
                        return Trigger{7.3598, 7.3598, StartRule_7_3598, StopRule_7_3598, true};
                    }
                    else
                    {
                        return Trigger{7.3518, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < MAC5 && MAC2 < UBC8)
                {
                    return Trigger{7.3547, -7.3547, nullptr, nullptr, true};
                }
                else if (SEMC5 >= SEMC8)
                {
                    if (MAL2 > MAC4 && SEMC1 < MAC1)
                    {
                        return Trigger{7.3597, 7.3597, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3517, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 < SEMC8)
                {
                    if (MAL2 > UBC13 && SEMC13 > UBC13 && C13_SEMTrend != -0.1)
                    {
                        return Trigger{7.3596, 7.3596, nullptr, nullptr, true};
                    }
                    else if ((SEMC4 < MAC4 || SEMC4 < MAC3) && MAL2 < MAC3 && MAL2 > MAC5)
                    {
                        return Trigger{7.3595, 7.3595, nullptr, nullptr, true};
                    }
                    else if (SEMC4 > UBC1)
                    {
                        return Trigger{7.3546, -7.3546, nullptr, nullptr, true};
                    }
                    else if (MAL2 > SEMC13 && SEMC1 > SEMC13 && SEMC2 > SEMC13 && SEMC3 > SEMC13)
                    {
                        if (SEMC1 < MAC1 && SEMC2 > MAC2 && C3_SEMTrend != -0.1)
                        {
                            return Trigger{7.3594, 7.3594, nullptr, nullptr, true};
                        }
                        else if (MAC1 > MAC3)
                        {
                            return Trigger{7.3593, 7.3593, nullptr, nullptr, true};
                        }
                        else if (MAC1 < MAC3)
                        {
                            return Trigger{7.3545, -7.3545, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.3516, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < SEMC1 && MAL2 < SEMC5 && SEMC1 > UBC1)
                    {
                        return Trigger{7.3544, -7.3544, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3515, 0, nullptr, nullptr, true};
                    }
                }
            }
            else
            {
                return Trigger{7.3514, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.34)
        {
            if (SEMC13 > MAC13 && SEMC21 > LBC21 && SEMC21 < UBC21 && (SEMC21 < SEMC89 || SEMC21 < SEMC55) && MAC21 > MAC89 && SEMC13 > SEMC21 && SEMC89 < UBC21 && SEMC55 < UBC21 && SEMC34 < UBC21 && SEMC89 > MAC21 && SEMC55 > MAC21)
            {
                if (MAC3 <= MAC13)
                {
                    return Trigger{7.3449, -7.3449, nullptr, nullptr, true};
                }
                else if (MAC3 > MAC13)
                {
                    if (SEMC5 < MAC5 && SEMC3 < LBC3 && MAC2 > MAC13)
                    {
                        return Trigger{7.3499, 7.3499, nullptr, nullptr, true};
                    }
                    else if (C3_SEMTrend == -0.1 && MAL2 < SEMC3)
                    {
                        return Trigger{7.3448, -7.3448, nullptr, nullptr, true};
                    }
                    else if (SEMC5 > MAC5 || SEMC3 > LBC3)
                    {
                        return Trigger{7.3447, -7.3447, nullptr, nullptr, true};
                    }
                    else if (MAC2 < MAC13)
                    {
                        return Trigger{7.3446, -7.3446, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3419, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAL2 < UBC13)
            {
                if (MAL2 > MAC13 && MAL2 > MAC21 && MAL2 > SEMC13 && MAL2 > SEMC21)
                {
                    if (MAL2 > UBC21)
                    {
                        return Trigger{7.3498, 7.3498, nullptr, nullptr, true};
                    }
                    else if (MAL2 < UBC21 && MAL2 > MAC1 && C1_SEMTrend != -0.1)
                    {
                        return Trigger{7.3445, -7.3445, nullptr, nullptr, true};
                    }
                    else if (MAL2 < UBC21 && MAL2 < MAC1)
                    {
                        return Trigger{7.3444, -7.3444, nullptr, nullptr, true};
                    }
                    else if (MAL2 < UBC21 && MAL2 < SEMC1 && C1_SEMTrend == -0.1)
                    {
                        return Trigger{7.3443, -7.3443, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3418, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 < MAC8)
                {
                    if (SEMC8 < LBC8)
                    {
                        if (SEMC5 < MAC5 && MAL2 > SEMC5)
                        {
                            return Trigger{7.3497, 7.3497, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.3417, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 < MAC5)
                    {
                        return Trigger{7.3496, 7.3496, StartRule_7_3496, nullptr, true};
                    }
                    else if (SEMC5 > MAC5 && C5_SEMTrend != -0.1)
                    {
                        if (MAL2 > SEMC5)
                        {
                            return Trigger{7.3495, 7.3495, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.3416, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{7.3415, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC8 > UBC8 && SEMC5 < UBC8 && SEMC4 < UBC8 && SEMC3 < UBC8 && SEMC2 < UBC8 && SEMC1 < UBC8)
                {
                    return Trigger{7.3442, -7.3442, nullptr, nullptr, true};
                }
                else if (MAL1 > LBC5 && MAL2 > LBC5 && MAL2 < SEMC5 && MAL1 < SEMC5)
                {
                    return Trigger{7.3441, -7.3441, nullptr, nullptr, true};
                }
                else if (SEMC5 < MAC5)
                {
                    if (MAL2 < MAC5)
                    {
                        return Trigger{7.3494, 7.3494, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3414, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < MAC3)
                {
                    if (MAL2 < MAC3)
                    {
                        return Trigger{7.3493, 7.3493, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3413, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.3412, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= UBC13)
            {
                if (SEMC5 <= UBC5)
                {
                    if (SEMC5 > MAC5 && C5_SEMTrend != -0.1 && MAL2 > SEMC5)
                    {
                        return Trigger{7.3492, 7.3492, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3411, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 > UBC5)
                {
                    if (SEMC5 < SEMC8)
                    {
                        return Trigger{7.3439, -7.3439, StartRule_7_3439, nullptr, true};
                    }
                    else if (SEMC8 < UBC8)
                    {
                        if (SEMC5 > UBC5 && C5_SEMTrend != -0.1 && MAL2 > SEMC5)
                        {
                            return Trigger{7.3487, 7.3487, nullptr, nullptr, true};
                        }
                        else if (MAL2 < SEMC1 && MAL2 < SEMC5)
                        {
                            return Trigger{7.3438, -7.3438, nullptr, nullptr, true};
                        }
                        else if (MAL2 >= SEMC1 && MAL2 < SEMC5)
                        {
                            return Trigger{7.3437, -7.3437, StartRule_7_3437, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.3405, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC8 >= UBC8)
                    {
                        if (MAC1 > UBC5)
                        {
                            if (C8_SEMTrend != -0.1 && SEMC1 > MAC1 && MAL2 > MAC1 && MAL1 > MAC1 && SEMC4 > SEMC5)
                            {
                                return Trigger{7.3491, 7.3491, nullptr, nullptr, true};
                            }
                            else if (SEMC1 >= MAC1)
                            {
                                return Trigger{7.3436, -7.3436, StartRule_7_3436, nullptr, true};
                            }
                            else if (SEMC2 > UB2C1)
                            {
                                return Trigger{7.3435, -7.3435, StartRule_7_3435, nullptr, true};
                            }
                            else if (MAL2 < MAC2)
                            {
                                return Trigger{7.3434, -7.3434, nullptr, nullptr, true};
                            }
                            else if (MAL2 > UBC4)
                            {
                                return Trigger{7.3433, -7.3433, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < MAC1)
                            {
                                return Trigger{7.3489, 7.3489, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.3409, 0, nullptr, nullptr, true};
                            }
                        }

                        if (MAC1 <= UBC5)
                        {
                            if (MAL2 > MAC3 && SEMC1 < MAC1 && SEMC2 < UBC2 && MAL2 < MAC1 && MAL1 < MAC1)
                            {
                                return Trigger{7.3488, 7.3488, nullptr, nullptr, true};
                            }
                            else if (MAL2 < MAC3 || SEMC2 > UBC2 || SEMC1 > MAC1)
                            {
                                return Trigger{7.3432, -7.3432, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.3408, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                }
                else
                {
                    return Trigger{7.3407, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.3406, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.32)
        {
            if (MAL2 >= SEMC13 && MAL2 >= SEMC21)
            {
                if (SEMC1 <= MAC1)
                {
                    if (MAL2 > MAC2)
                    {
                        return Trigger{7.3299, 7.3299, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3219, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 > MAC1)
                {
                    if (MAL2 > SEMC5)
                    {
                        return Trigger{7.3218, 0, nullptr, nullptr, true};
                    }

                    if (MAL2 <= SEMC5)
                    {
                        return Trigger{7.3249, -7.3249, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAL2 < SEMC13 && MAL2 < SEMC21)
            {
                return Trigger{7.3298, 7.3298, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC13 && MAL2 > SEMC21)
            {
                return Trigger{7.3248, -7.3248, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.3217, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.29)
        {
            if (C8_UBLB2_Dir == 1)
            {
                return Trigger{7.2998, 7.2998, nullptr, nullptr, true};
            }
            else if (MAL1 < LBC3 && MAL3 < LBC3)
            {
                return Trigger{7.2949, -7.2949, nullptr, nullptr, true};
            }
            else if (SEMC3 <= MAC3)
            {
                if (SEMC1 > SEMC2)
                {
                    return Trigger{7.2999, 7.2999, StartRule_7_2999, StopRule_7_2999, true};
                }
                else
                {
                    return Trigger{7.2919, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 > MAC3)
            {
                return Trigger{7.2948, -7.2948, StartRule_7_2948, nullptr, true};
            }
        }

        if (basicTrigger == 7.28)
        {
            if (SEMC5 < LB2C13 && SEMC5 < LB2C21)
            {
                if (MAL1 < LB2C13 && MAL1 < LB2C21 && MAL2 < LB2C13 && MAL2 < LB2C21)
                {
                    return Trigger{7.2899, 7.2899, nullptr, nullptr, true};
                }
                else if (MAL2 < MAL1 && MAL2 < SEMC8)
                {
                    return Trigger{7.2849, -7.2849, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2819, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL1 > MAC1 && MAL2 > MAC1 && MAL2 > MAC5 && MAL2 < UBC5)
            {
                if ((MAL2 > SEMC2 && MAL2 > SEMC3) || C5_UBLB1_Dir == 1)
                {
                    return Trigger{7.2898, 7.2898, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2818, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC1 && MAL2 < SEMC2 && MAL2 > MAC5)
            {
                return Trigger{7.2848, -7.2848, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC1 && MAL2 < SEMC2 && MAL2 > UBC5 && SEMC1 > UBC1)
            {
                return Trigger{7.2847, -7.2847, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1 && MAL2 < SEMC5 && MAL2 < LBC5)
            {
                return Trigger{7.2846, -7.2846, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.2817, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.26)
        {
            if (MAL1 > SEMC3 && MAL2 > SEMC3 && MAL3 > SEMC3)
            {
                if (MAL2 > UB2C5)
                {
                    return Trigger{7.2699, 7.2699, StartRule_7_2699, nullptr, true};
                }
                else
                {
                    return Trigger{7.2619, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.2649, -7.2649, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.25)
        {
            if (MAL2 < MAC5)
            {
                if (MAL1 > MAC5)
                {
                    if (SEMC8 < UBC5 && SEMC8 < UBC8 && SEMC5 > UBC5)
                    {
                        return Trigger{7.2549, -7.2549, nullptr, nullptr, true};
                    }
                    else if (SEMC5 < SEMC8 && (SEMC3 > UBC5 || SEMC2 > UBC5))
                    {
                        return Trigger{7.2548, -7.2548, nullptr, nullptr, true};
                    }
                    else if (LBC2 > MAC5 && SEMC2 < LBC2)
                    {
                        return Trigger{7.2599, 7.2599, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2519, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL1 <= MAC5)
                {
                    return Trigger{7.2547, -7.2547, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < UBC8)
            {
                if (MAC1 >= MAC3)
                {
                    return Trigger{7.2598, 7.2598, nullptr, nullptr, true};
                }
                else if (MAC1 < MAC3 && MAC1 < SEMC8 && SEMC3 < SEMC5)
                {
                    return Trigger{7.2546, -7.2546, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2518, 0, nullptr, nullptr, true};
                }
            }
            else if (LB2C2 >= UBC8)
            {
                if (SEMC2 <= LBC2)
                {
                    return Trigger{7.2597, 7.2597, nullptr, nullptr, true};
                }
                else if (SEMC2 > LBC2 && MAL2 < UBC5 && MAL2 < SEMC8)
                {
                    return Trigger{7.2545, -7.2545, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2517, 0, nullptr, nullptr, true};
                }
            }
            else if (LBC2 >= UBC8)
            {
                if (SEMC3 <= MAC3)
                {
                    return Trigger{7.2516, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 < UB2C8 && SEMC21 > LBC21 && SEMC8 > SEMC13 && MAL3 > LB2C2 && SEMC3 > MAC3 && MAL2 < MAC1)
                {
                    return Trigger{7.2544, -7.2544, nullptr, nullptr, true};
                }
                else if (SEMC3 > MAC3 && MAL2 < MAC1)
                {
                    return Trigger{7.2543, -7.2543, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2515, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 > UBC3 && MAL2 < MAC1)
            {
                return Trigger{7.2542, -7.2542, nullptr, nullptr, true};
            }
            else if (MAC3 > UBC8)
            {
                if (MAC2 < UBC5 && MAC1 > MAC3 && SEMC2 < MAC3)
                {
                    if (MAC5 > UBC21 && MAC1 > UBC8)
                    {
                        return Trigger{7.2596, 7.2596, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2514, 0, nullptr, nullptr, true};
                    }
                }
                else if ((MAC1 < MAC3 || SEMC2 > MAC3) && MAL2 < MAC1)
                {
                    return Trigger{7.2541, -7.2541, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2513, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC2 < LBC2)
            {
                return Trigger{7.2512, 0, nullptr, nullptr, true};
            }
            else if (MAL1 > LBC2 && SEMC3 < SEMC5 && SEMC3 < SEMC8)
            {
                return Trigger{7.2539, -7.2539, nullptr, nullptr, true};
            }
            else if (MAL1 < LBC2)
            {
                return Trigger{7.2511, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.2509, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.24)
        {
            return Trigger{7.2499, 7.2499, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.23)
        {
            if (SEMC3 >= SEMC5)
            {
                if (MAL2 > SEMC5)
                {
                    return Trigger{7.2399, 7.2399, nullptr, nullptr, true};
                }
                else if (SEMC1 <= MAC1)
                {
                    return Trigger{7.2398, 7.2398, StartRule_7_2398, nullptr, true};
                }
                else if (SEMC1 > MAC1)
                {
                    return Trigger{7.2397, 7.2397, StartRule_7_2397, nullptr, true};
                }
            }
            else if (SEMC3 < SEMC5)
            {
                if (SEMC2 < SEMC3)
                {
                    return Trigger{7.2349, -7.2349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2319, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.22)
        {
            if (SEMC5 > UB2C8)
            {
                if (SEMC5 > UB2C13 && SEMC5 > UB2C21)
                {
                    if (MAL2 < SEMC1 || MAL2 < MAC1)
                    {
                        return Trigger{7.2249, -7.2249, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2219, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.2299, 7.2299, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > SEMC8)
            {
                if (SEMC1 <= MAC1)
                {
                    return Trigger{7.2298, 7.2298, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && MAL2 < SEMC1 && (MAL2 < SEMC2 || MAL2 < SEMC3))
                {
                    return Trigger{7.2248, -7.2248, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2218, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < UBC8)
            {
                if (SEMC4 > UBC5 || SEMC3 > UBC5 || SEMC2 > UBC5)
                {
                    return Trigger{7.2247, -7.2247, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2217, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= UBC8)
            {
                if (MAL2 >= UBC5)
                {
                    if (SEMC1 < MAC1)
                    {
                        return Trigger{7.2297, 7.2297, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > UBC1 && SEMC2 > UBC1)
                    {
                        return Trigger{7.2246, -7.2246, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2216, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < UBC5)
                {
                    if (SEMC4 < SEMC8 && SEMC3 < SEMC4)
                    {
                        return Trigger{7.2296, 7.2296, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC2 && MAL2 < MAL1)
                    {
                        return Trigger{7.2245, -7.2245, nullptr, nullptr, true};
                    }
                    else if (MAL2 < MAC1)
                    {
                        return Trigger{7.2244, -7.2244, StartRule_7_2244, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2215, 0, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 7.21)
        {
            if (C5_SEMTrend == -0.1)
            {
                if (MAL2 < MAC5 && MAL2 < SEMC5 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < MAC1 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC2 < SEMC3 && SEMC3 < SEMC4)
                {
                    return Trigger{7.2149, -7.2149, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.2119, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_SEMTrend != -0.1)
            {
                if (MAL2 > MAC5)
                {
                    if (SEMC1 > UBC1 && SEMC2 > UBC1 && SEMC1 < SEMC2 && MAL2 > UBC5 && MAL2 < SEMC1 && MAL2 < SEMC2)
                    {
                        return Trigger{7.2148, -7.2148, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2118, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 <= MAC5)
                {
                    if (SEMC2 < MAC2 && MAL2 > LBC5 && MAL2 > SEMC2 && MAL2 > SEMC1)
                    {
                        return Trigger{7.2199, 7.2199, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.2117, 0, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 7.19)
        {
            if (MAL2 >= SEMC5)
            {
                return Trigger{7.1999, 7.1999, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC5)
            {
                if (MAL2 <= LB2C5)
                {
                    return Trigger{7.1998, 7.1998, StartRule_7_1998, nullptr, true};
                }
                else if (MAL2 <= LBC5)
                {
                    if (MAL2 >= LBC3)
                    {
                        return Trigger{7.1997, 7.1997, nullptr, nullptr, true};
                    }
                    else if (MAL2 < LBC3)
                    {
                        if (SEMC4 < MAC4 && SEMC4 > LBC4 && MAL2 < SEMC4)
                        {
                            return Trigger{7.1949, -7.1949, nullptr, nullptr, true};
                        }
                        else if (SEMC4 < LBC4 && MAL2 < SEMC4 && UBC1 > MAC2)
                        {
                            return Trigger{7.1947, -7.1947, StartRule_7_1947, nullptr, true};
                        }
                        else if (SEMC4 < LBC4 && MAL2 < SEMC4 && UBC1 < MAC5)
                        {
                            return Trigger{7.1948, -7.1948, StartRule_7_1948, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.1919, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (MAL2 <= MAC5)
                {
                    return Trigger{7.1918, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1917, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.18)
        {
            if (MAL2 >= MAC5)
            {
                return Trigger{7.1899, 7.1899, nullptr, nullptr, true};
            }

            if (MAL2 < MAC5)
            {
                if (MAL2 >= LBC3)
                {
                    return Trigger{7.1898, 7.1898, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC3)
                {
                    if (MAL2 < SEMC2 && MAL2 < SEMC3 && SEMC3 < MAC3)
                    {
                        return Trigger{7.1849, -7.1849, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC3 && SEMC3 < MAC3 && SEMC4 < MAC4)
                    {
                        return Trigger{7.1848, -7.1848, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1819, 0, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 7.17)
        {
            if (SEMC5 >= MAC5)
            {
                if (MAL2 > SEMC5)
                {
                    if (MAL2 > UBC5)
                    {
                        return Trigger{7.1799, 7.1799, nullptr, nullptr, true};
                    }

                    if (MAL2 > UBC5)
                    {
                        return Trigger{7.1719, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > MAC5)
                {
                    if (SEMC5 < UBC5 && UBC5 > LBC21 && MAL2 < MAC8 && MAL2 < MAC13 && SEMC8 < MAC8 && MAL2 < SEMC5)
                    {
                        return Trigger{7.1749, -7.1749, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > MAC1 && SEMC2 > MAC2 && MAL2 < SEMC1 && MAL2 < SEMC2)
                    {
                        return Trigger{7.1748, -7.1748, nullptr, nullptr, true};
                    }
                    else if (MAL2 > UBC5 && MAL2 > UBC8)
                    {
                        return Trigger{7.1798, 7.1798, nullptr, nullptr, true};
                    }
                    else if (MAL2 < UBC5 && MAC1 < UBC5 && SEMC5 > UBC5 && SEMC8 > UBC8 && MAL2 < SEMC5 && MAL2 < SEMC8)
                    {
                        return Trigger{7.1747, -7.1747, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1718, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 <= MAC5)
                {
                    if (SEMC5 < UBC5 && UBC5 > LBC21 && MAL2 < MAC8 && MAL2 < MAC13 && SEMC8 < MAC8 && MAL2 < SEMC5 && SEMC1 < MAC1 && MAL2 < SEMC3)
                    {
                        return Trigger{7.1746, -7.1746, nullptr, nullptr, true};
                    }
                    else if (UBC5 > LBC21 && MAL2 < SEMC8 && MAL2 < SEMC5 && (SEMC5 < SEMC8 || SEMC5 > UBC5 || SEMC8 > UBC8 || (MAL2 < LBC3 && MAL2 < LBC2 && MAL2 < SEMC3)))
                    {
                        return Trigger{7.1745, -7.1745, nullptr, nullptr, true};
                    }
                    else if (MAL2 > MAC1 && MAL1 > MAC1 && SEMC1 > MAC1)
                    {
                        return Trigger{7.1797, 7.1797, nullptr, nullptr, true};
                    }
                    else if (MAL2 > MAC1 && MAL1 > MAC1 && SEMC1 > MAC1)
                    {
                        return Trigger{7.1717, 0, nullptr, nullptr, true};
                    }
                }
            }

            if (SEMC5 < MAC5)
            {
                if (MAL2 > LBC3 && SEMC3 < MAC3 && SEMC2 < UBC2 && SEMC1 < UBC1 && (MAL2 > SEMC8 || MAL2 > SEMC5))
                {
                    return Trigger{7.1796, 7.1796, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC3)
                {
                    if (MAL2 < SEMC3 && SEMC3 > LBC3 && (SEMC2 < LBC2 || SEMC1 < LBC1))
                    {
                        return Trigger{7.1744, -7.1744, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC4 && SEMC4 < LBC4 && SEMC3 < LBC3 && SEMC2 < LBC2)
                    {
                        return Trigger{7.1743, -7.1743, nullptr, nullptr, true};
                    }
                    else if (MAL2 < LBC3 && SEMC8 < LBC3 && SEMC3 > SEMC8 && SEMC2 < LBC2)
                    {
                        return Trigger{7.1742, -7.1742, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1716, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 <= MAC5)
                {
                    if ((cClose > UBC1 && SEMC1 < UBC1) || (cClose > UBC1 && cClose > SEMC1 && SEMC1 > UBC1))
                    {
                        return Trigger{7.1795, 7.1795, nullptr, StopRule_7_1795, true};
                    }
                    else
                    {
                        return Trigger{7.1741, -7.1741, StartRule_7_1741, nullptr, true};
                    }
                }
                else if (MAL2 > MAC5)
                {
                    if ((MAL2 < UBC5 || MAL2 < MAC8) && MAL2 < UBC8 && MAL2 < SEMC2 && SEMC2 > MAC2)
                    {
                        return Trigger{7.1739, -7.1739, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1715, 0, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 7.16)
        {
            if (SEMC1 <= UBC1)
            {
                return Trigger{7.1699, 7.1699, StartRule_7_1699, nullptr, true};
            }
            else if (SEMC1 > UBC1 && C1_SEMTrend == -0.1)
            {
                return Trigger{7.1649, -7.1649, StartRule_7_1649, nullptr, true};
            }
            else
            {
                return Trigger{7.1619, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.15)
        {
            if (SEMC5 < SEMC8 || MAL2 < SEMC8)
            {
                if (SEMC8 > UBC8)
                {
                    if (SEMC1 < UBC1 && SEML1 < UBC1 && SEML1 < UBC1 && SEMC13 > UBC8)
                    {
                        return Trigger{7.1599, 7.1599, nullptr, StopRule_7_1599, true};
                    }
                    else
                    {
                        return Trigger{7.1549, -7.1549, StartRule_7_1549, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.1519, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.14)
        {
            if (SEMC8 < SEMC13)
            {
                if (SEMC13 >= UBC13)
                {
                    return Trigger{7.1499, 7.1499, nullptr, nullptr, true};
                }
                else if (SEMC13 < UBC13)
                {
                    if (MAL2 > SEMC13 && MAL2 > SEMC21)
                    {
                        if (SEMC1 < UBC1 && SEML1 < MAL1)
                        {
                            return Trigger{7.1498, 7.1498, nullptr, nullptr, true};
                        }
                        else if (SEMC1 >= UBC1)
                        {
                            return Trigger{7.1449, -7.1449, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.1419, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < SEMC13 && MAL2 < SEMC21)
                    {
                        return Trigger{7.1448, -7.1448, nullptr, nullptr, true};
                    }
                    else if ((MAL2 < SEMC13 || MAL2 < SEMC21) && (MAL2 < SEMC5 || MAL2 < SEMC3 || MAL2 < SEMC2))
                    {
                        return Trigger{7.1447, -7.1447, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1418, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAL2 < SEMC13)
            {
                if (MAL2 < SEMC2 && MAL2 < SEMC3)
                {
                    return Trigger{7.1446, -7.1446, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1417, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 < UBC13 && SEMC21 > UBC21 && SEMC3 > MAC3)
            {
                if (MAL2 > SEMC3)
                {
                    return Trigger{7.1497, 7.1497, nullptr, nullptr, true};
                }
                else if (MAL2 <= SEMC3)
                {
                    return Trigger{7.1445, -7.1445, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < UBC8)
            {
                if (MAC5 < MAC8)
                {
                    if (MAL2 > MAC3)
                    {
                        return Trigger{7.1496, 7.1496, nullptr, nullptr, true};
                    }
                    else if (MAL2 <= MAC3 && MAC1 < UBC5)
                    {
                        return Trigger{7.1444, -7.1444, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1416, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < MAC3)
                {
                    if (MAL2 < SEMC3)
                    {
                        return Trigger{7.1495, 7.1495, StartRule_7_1495, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1415, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 < SEMC5 && SEMC3 < SEMC5 && SEMC3 > UBC3 && MAL2 < MAC1)
                {
                    return Trigger{7.1443, -7.1443, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1414, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= UBC8)
            {
                if (MAL2 >= UBC5)
                {
                    if (MAL2 > SEMC5)
                    {
                        if (C5_SEMTrend != -0.1)
                        {
                            return Trigger{7.1413, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 >= SEMC3)
                        {
                            if (SEMC1 < SEMC2 && SEMC1 < UB2C5)
                            {
                                return Trigger{7.1494, 7.1494, nullptr, nullptr, true};
                            }
                            else if (SEMC1 > SEMC2 && SEMC1 > UBC1)
                            {
                                return Trigger{7.1442, -7.1442, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.1412, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < SEMC3)
                        {
                            if (((MAL3 < MAL2 && MAL3 < MAL1) || MAL2 < MAL1) && SEMC2 < SEMC3 && SEMC1 < SEMC4 && SEMC4 > SEMC5 && SEMC3 > SEMC5 && SEMC2 > SEMC4)
                            {
                                return Trigger{7.1411, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < SEMC2 && SEMC1 < SEMC3 && SEMC1 > SEMC4 && MAL2 < SEMC1)
                            {
                                return Trigger{7.1441, 7.1441, nullptr, nullptr, true};
                            }
                            else if (SEMC2 < SEMC4 && SEMC1 < SEMC3 && SEMC1 < SEMC2 && SEMC1 > MAC1 && MAL2 < SEMC1)
                            {
                                return Trigger{7.1439, -7.1439, nullptr, nullptr, true};
                            }
                            else if (SEMC2 > SEMC3 && SEMC1 < SEMC3 && SEMC1 < SEMC2 && SEMC1 > MAC1 && MAL2 < SEMC1)
                            {
                                return Trigger{7.1438, -7.1438, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.1409, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{7.1408, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC2 > UBC5)
                    {
                        if (SEMC1 > MAC1 && MAL2 > MAC1 && MAL1 > MAC1 && MAC1 > UBC4 && SEMC8 > SEMC21)
                        {
                            return Trigger{7.1493, 7.1493, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < MAC1)
                        {
                            if (SEMC2 > UBC2 && SEMC3 > UBC3 && MAC1 > UBC4 && SEMC1 < MAC1)
                            {
                                return Trigger{7.1492, 7.1492, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.1491, 7.1491, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{7.1407, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC1 > UBC5)
                    {
                        if (SEMC1 > MAC1 && MAL2 > MAC1 && MAL1 > MAC1)
                        {
                            return Trigger{7.1489, 7.1489, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.1406, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{7.1405, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC2 > UBC8)
                {
                    return Trigger{7.1404, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1403, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.13)
        {
            if (MAL2 > SEMC3)
            {
                if (SEMC1 > SEMC2 && MAL2 > MAL1)
                {
                    return Trigger{7.1399, 7.1399, nullptr, nullptr, true};
                }
                else if ((SEMC1 < SEMC2 || MAL2 < MAL1) && MAL2 < SEMC2 && MAL2 < SEMC1)
                {
                    return Trigger{7.1349, -7.1349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1319, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < SEMC2)
            {
                return Trigger{7.1348, -7.1348, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.1318, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.12)
        {
            if (SEMC2 > MAC2)
            {
                if (MAL2 < SEMC2 && (MAL2 < MAL1 || SEMC1 < SEMC2))
                {
                    return Trigger{7.1249, -7.1249, nullptr, nullptr, true};
                }
                else if (SEMC3 > UBC3 && SEMC2 > UBC2 && MAL2 < SEMC2 && MAL2 < SEMC3)
                {
                    return Trigger{7.1248, -7.1248, nullptr, nullptr, true};
                }
                else if (SEMC3 > MAC3 && SEMC2 > MAC2 && SEMC2 < SEMC3 && MAL2 < SEMC3)
                {
                    return Trigger{7.1247, -7.1247, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1219, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC2 <= MAC2)
            {
                if (MAC5 > MAC8)
                {
                    return Trigger{7.1299, 7.1299, StartRule_7_1299, nullptr, true};
                }
                else
                {
                    return Trigger{7.1218, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.11)
        {
            if (SEMC5 > UB2C8)
            {
                if (MAL2 < SEMC5 && SEMC2 > UBC1 && MAL2 > UBC5 && LB2C1 < UBC4)
                {
                    return Trigger{7.1149, -7.1149, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1119, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC5 < MAC8)
            {
                if ((MAL2 < SEMC5 || MAC2 < UBC5) && SEMC5 > UBC5 && MAL2 > UBC5 && SEMC8 < UBC8 && LB2C1 < UBC4)
                {
                    return Trigger{7.1148, -7.1148, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1118, 0, nullptr, nullptr, true};
                }
            }
            else if (LB2C1 > UBC4)
            {
                if (SEMC4 > UBC2 || SEMC4 > UBC1)
                {
                    return Trigger{7.1199, 7.1199, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1117, 0, nullptr, nullptr, true};
                }
            }
            else if (LBC1 > UBC4)
            {
                if (MAL2 > SEMC5 && SEMC5 > UBC5 && MAL2 > SEMC8 && SEMC8 > UBC8)
                {
                    return Trigger{7.1198, 7.1198, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC5 && MAL2 < SEMC8 && MAC2 < UBC5)
                {
                    return Trigger{7.1147, -7.1147, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC5 && MAC2 < UBC5)
                {
                    return Trigger{7.1146, -7.1146, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1116, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC2 > UBC5)
            {
                if ((MAL2 > SEMC5 && SEMC5 > UBC5) || (MAL2 > SEMC8 && SEMC8 > UBC8))
                {
                    return Trigger{7.1197, 7.1197, nullptr, nullptr, true};
                }
                else if (SEMC2 < SEMC5 && MAL2 > UBC5 && SEMC2 > UBC1 && SEMC5 > SEMC8 && MAL2 > SEMC8)
                {
                    return Trigger{7.1196, 7.1196, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC2 && MAL2 < SEMC5 && SEMC2 > SEMC5)
                {
                    return Trigger{7.1145, -7.1145, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1115, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > UBC5)
            {
                if (MAL2 > UBC4)
                {
                    return Trigger{7.1195, 7.1195, nullptr, nullptr, true};
                }
                else if (MAL2 > UBC5)
                {
                    if (MAC1 < SEMC5 && MAL2 < SEMC5 && SEMC2 > SEMC5)
                    {
                        return Trigger{7.1144, -7.1144, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.1114, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > UBC8 && MAL1 > UBC5)
                {
                    return Trigger{7.1143, -7.1143, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.1113, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 < UBC5 && SEMC2 > UBC5 && MAL2 < SEMC5)
            {
                return Trigger{7.1142, -7.1142, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.1112, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.06)
        {
            if (SEMC1 < SEMC5)
            {
                return Trigger{7.0649, -7.0649, nullptr, nullptr, true};
            }
            else if (SEMC8 <= UBC8)
            {
                if (MAL2 > UB2C5)
                {
                    if (SEMC1 > UBC1 && MAL2 < SEMC1 && MAL2 < SEMC2 && (SEML1 > MAL2 || SEML2 > MAL2))
                    {
                        return Trigger{7.0648, -7.0648, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0619, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < SEMC21 && SEMC21 < UBC21)
                {
                    if (SEMC1 > MAC1 && MAL2 < SEMC1 && MAL2 < SEMC2)
                    {
                        return Trigger{7.0647, -7.0647, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0618, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 < SEMC4 && SEMC3 < SEMC4)
                {
                    if (SEMC1 > MAC1 && SEMC2 > UBC2 && SEMC3 > UBC3 && MAL2 > UBC2 && SEMC1 < SEMC4)
                    {
                        return Trigger{7.0699, 7.0699, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > UBC1 && SEMC1 > SEMC4)
                    {
                        return Trigger{7.0646, -7.0646, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0617, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 > MAC1)
                {
                    if (cParam.C5_SEM_LB2_Status == 0)
                    {
                        if (MAL2 > MAC1 && MAL2 > UBC4)
                        {
                            return Trigger{7.0698, 7.0698, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.0616, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < UBC2)
                    {
                        return Trigger{7.0697, 7.0697, StartRule_7_0697, nullptr, true};
                    }
                    else if (MAL2 >= UBC2)
                    {
                        if (SEMC3 < SEMC5 && SEMC3 < UBC3 && SEMC2 > UBC2 && SEMC4 > UBC4)
                        {
                            return Trigger{7.0696, 7.0696, nullptr, nullptr, true};
                        }
                        else if (SEML1 > MAL1)
                        {
                            if (SEML1 < UBC1 || SEMC1 < UBC1)
                            {
                                return Trigger{7.0695, 7.0695, nullptr, nullptr, true};
                            }
                            else if (SEML1 > UBC1 && SEMC1 > UBC1 && SEML1 > UBL1)
                            {
                                return Trigger{7.0645, -7.0645, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.0615, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC1 > SEMC2)
                        {
                            if (SEML1 < MAL1)
                            {
                                return Trigger{7.0694, 7.0694, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{7.0614, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{7.0613, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (SEMC1 <= MAC1)
                {
                    return Trigger{7.0644, -7.0644, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 > UBC8)
            {
                if (MAL2 < UBC3)
                {
                    return Trigger{7.0643, -7.0643, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && SEMC1 < UBC1)
                {
                    if (SEMC2 > UBC2 && SEMC3 > UBC3 && SEMC4 > UBC4 && SEMC1 > SEMC4)
                    {
                        return Trigger{7.0693, 7.0693, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0642, -7.0642, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 > UBC1)
                {
                    return Trigger{7.0641, -7.0641, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1)
                {
                    return Trigger{7.0692, 7.0692, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.05)
        {
            if (MAL2 > UB2C8)
            {
                return Trigger{7.0549, -7.0549, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC8)
            {
                if (MAL2 > MAC3 && SEMC2 < MAC2)
                {
                    return Trigger{7.0599, 7.0599, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC3)
                {
                    return Trigger{7.0548, -7.0548, nullptr, nullptr, true};
                }
                else if (SEMC2 > MAC2)
                {
                    return Trigger{7.0547, -7.0547, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0519, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC2 > UB2C8)
            {
                if (MAL2 > MAC1 && MAL1 > MAC1 && SEMC1 > MAC1 && SEMC3 > SEMC5)
                {
                    return Trigger{7.0598, 7.0598, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC1 || SEMC2 > SEMC3 || (MAL2 < MAC1 && MAL1 < MAC1))
                {
                    return Trigger{7.0546, -7.0546, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0518, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 > UB2C8)
            {
                if (SEMC2 > UBC2 && SEMC1 > MAC1 && (SEMC1 < UBC1 || SEMC1 < SEMC2))
                {
                    return Trigger{7.0545, -7.0545, nullptr, nullptr, true};
                }
                else if (SEMC1 > SEMC8 && MAL2 > SEMC8)
                {
                    if (SEMC1 < MAC1 || SEMC2 < MAC2)
                    {
                        return Trigger{7.0597, 7.0597, nullptr, nullptr, true};
                    }
                    else if (MAL2 < SEMC1 && MAL2 < SEMC2 && (SEMC1 < UBC1 || SEMC1 < SEMC2))
                    {
                        return Trigger{7.0544, -7.0544, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0517, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 > MAC2 && SEMC1 > LBC1)
                {
                    return Trigger{7.0543, -7.0543, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0516, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                if (SEMC1 > SEMC8 && MAL2 > MAC2 && (MAL2 > MAL1 || MAL1 > MAC1))
                {
                    return Trigger{7.0596, 7.0596, StartRule_7_0596, nullptr, true};
                }
                else if (MAL2 < MAL1 && MAL1 < MAC1)
                {
                    return Trigger{7.0542, -7.0542, nullptr, nullptr, true};
                }
                else if (SEMC1 < SEMC8)
                {
                    return Trigger{7.0541, -7.0541, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0515, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.04)
        {
            if (LBC1 >= UBC3)
            {
                if (SEMC2 < UB2C5 && SEMC1 < MAC1)
                {
                    return Trigger{7.0499, 7.0499, nullptr, nullptr, true};
                }
                else if (C1_UBLB2_Dir == -1 && MAL2 < SEMC1)
                {
                    return Trigger{7.0449, -7.0449, nullptr, nullptr, true};
                }
                else if (SEMC1 < SEMC4 && SEMC1 < SEMC5)
                {
                    return Trigger{7.0448, -7.0448, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0419, 0, nullptr, nullptr, true};
                }
            }
            else if (LBC1 < UBC3)
            {
                if (C1_UBLB2_Dir == -1)
                {
                    return Trigger{7.0447, -7.0447, nullptr, nullptr, true};
                }
                else if (C1_UBLB2_Dir == -1 && SEMC1 < UBC1 && (MAL2 < SEMC1 || MAL2 < MAL1))
                {
                    return Trigger{7.0446, -7.0446, nullptr, nullptr, true};
                }
                else if (LBC1 < UBC3 && (SEMC3 < UB2C8 || SEMC2 < UB2C8))
                {
                    return Trigger{7.0445, -7.0445, nullptr, nullptr, true};
                }
                else if (SEMC1 < SEMC4 && SEMC1 < SEMC5 && SEMC3 > SEMC5)
                {
                    return Trigger{7.0444, -7.0444, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0418, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.01)
        {
            if (SEMC1 > SEMC2 && SEMC3 > SEMC5)
            {
                if ((SEML1 > SEMC1 || SEML1 > SEMC2) && (SEML2 > SEMC1 || SEML2 > SEMC2))
                {
                    return Trigger{7.0199, 7.0199, nullptr, nullptr, true};
                }
                else if (SEML1 < MAL2 && SEML1 < MAL1 && SEML2 < MAL2 && SEML2 < MAL1)
                {
                    return Trigger{7.0198, 7.0198, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.0119, 0, nullptr, nullptr, true};
                }
            }
            else if (UBC1 < UB2C8)
            {
                return Trigger{7.0149, -7.0149, nullptr, nullptr, true};
            }
            else if (SEMC1 < SEMC2 && SEMC3 < SEMC5)
            {
                return Trigger{7.0148, -7.0148, nullptr, nullptr, true};
            }
            else if (SEMC1 < SEMC2 && SEML1 < SEMC3 && SEML1 < SEMC2 && SEML1 < SEMC1 && SEML1 < SEMC3 && SEML2 < SEMC2 && SEML2 < SEMC1)
            {
                return Trigger{7.0147, -7.0147, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.0118, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.79)
        {
            if (SEMC13 > LBC13 && SEMC21 > LBC21 && MAL2 > UBC5 && SEMC1 > MAC1 && C1_SEMTrend == -0.1 && LB2C1 < MAC2)
            {
                return Trigger{6.7949, -6.7949, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.7919, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.77)
        {
            if (SEMC5 < SEMC8 && SEMC5 < SEMC13 && SEMC5 < SEMC21 && SEMC5 > UBC5 && SEMC8 > UBC8 && SEMC13 > UBC13 && SEMC21 > UBC21)
            {
                if (MAL2 > UBC5 && SEMC1 > SEMC5 && MAL2 < MAC1)
                {
                    return Trigger{6.7749, -6.7749, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7719, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > UB2C8)
            {
                if (MAL2 > UB2C8)
                {
                    return Trigger{6.7799, 6.7799, nullptr, nullptr, true};
                }
                else if (MAL2 < UB2C8 && MAL2 < SEMC1)
                {
                    return Trigger{6.7748, -6.7748, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7718, 0, nullptr, nullptr, true};
                }
            }
            else if (LB2C1 > SEMC5)
            {
                if (MAL2 > UBC3 && SEMC8 > UBC8)
                {
                    return Trigger{6.7798, 6.7798, nullptr, nullptr, true};
                }
                else if (MAL2 < UBC3)
                {
                    return Trigger{6.7747, -6.7747, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7717, 0, nullptr, nullptr, true};
                }
            }
            else if (C1_UBLB2_Dir == 1)
            {
                if ((MAL2 > UBC3 || MAL1 > UBC3) && (SEMC2 < UB2C5 || SEMC3 < UB2C5) && SEMC8 < UB2C5)
                {
                    return Trigger{6.7797, 6.7797, nullptr, nullptr, true};
                }
                else if (MAL2 < UBC3 && MAL1 < UBC3)
                {
                    return Trigger{6.7746, -6.7746, nullptr, nullptr, true};
                }
                else if (SEMC2 > UB2C5 && SEMC3 > UB2C5)
                {
                    return Trigger{6.7745, -6.7745, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7716, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < UBC3 && MAL1 < UBC3)
            {
                return Trigger{6.7744, -6.7744, nullptr, nullptr, true};
            }
            else if (LB2C1 > UBC4)
            {
                return Trigger{6.7796, 6.7796, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC1)
            {
                return Trigger{6.7743, -6.7743, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.7715, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.76)
        {
            if (MAL2 > UBC5)
            {
                if (SEMC1 > SEMC5 && SEMC1 > UBC1)
                {
                    return Trigger{6.7649, -6.7649, nullptr, nullptr, true};
                }
                else if (SEMC1 <= SEMC5)
                {
                    return Trigger{6.7699, 6.7699, nullptr, nullptr, true};
                }
                else if (SEMC1 < UBC1 && SEMC1 > SEMC3 && MAL2 > MAC1 && SEMC3 > SEMC5)
                {
                    return Trigger{6.7695, 6.7695, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7619, 0, nullptr, nullptr, true};
                }
            }
            else if (UB2C1 < SEMC5)
            {
                return Trigger{6.7648, -6.7648, nullptr, nullptr, true};
            }
            else if (MAL2 <= MAC5)
            {
                if (SEMC2 < UBC5 && SEMC3 < UBC5 && SEMC4 < UBC5)
                {
                    return Trigger{6.7698, 6.7698, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7618, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 <= UBC5)
            {
                if (MAL2 < MAC2 && SEMC2 < MAC2)
                {
                    return Trigger{6.7697, 6.7697, nullptr, StopRule_6_7697, true};
                }
                else if (MAL2 > MAC2)
                {
                    if (MAL2 > UBC8)
                    {
                        return Trigger{6.7696, 6.7696, nullptr, StopRule_6_7696, true};
                    }
                    else
                    {
                        return Trigger{6.7617, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < MAC2 && SEMC2 > MAC2)
                {
                    return Trigger{6.7647, -6.7647, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7616, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.75)
        {
            if (MAL2 <= UB2C8)
            {
                return Trigger{6.7549, -6.7549, nullptr, nullptr, true};
            }
            else if (SEMC5 >= UB2C8)
            {
                if (SEMC1 >= MAC1)
                {
                    return Trigger{6.7548, -6.7548, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1)
                {
                    if (MAL2 < SEMC5)
                    {
                        return Trigger{6.7547, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.7519, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC1 < MAC1 && (MAL2 < SEMC5 || SEMC1 < SEMC5 || SEMC5 < UBC5))
            {
                return Trigger{6.7546, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC3 && (MAL2 > UB2C5 || MAL1 > UB2C5))
            {
                return Trigger{6.7545, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > SEMC3)
            {
                if (MAL2 > MAL1 && (SEMC2 < UB2C5 || SEMC3 < UB2C5))
                {
                    return Trigger{6.7599, 6.7599, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7518, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > MAC1 && SEMC1 < UB2C5)
            {
                return Trigger{6.7598, 6.7598, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.7517, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.74)
        {
            if (MAL3 < UBC3 && (MAL1 < UBC4 || MAL1 < UBC5 || MAL2 < UBC4 || MAL2 < UBC5 || MAL3 < UBC4 || MAL3 < UBC5))
            {
                if ((SEMC1 < SEMC3 || SEMC1 > MAC1) && C1_UBLB2_Dir == -1)
                {
                    return Trigger{6.7449, -6.7449, nullptr, nullptr, true};
                }
                else if (SEMC1 < SEMC3 || SEMC1 > MAC1)
                {
                    return Trigger{6.7448, -6.7448, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7419, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 < UBC3)
            {
                if (MAL2 > UBC2 && SEMC1 > UBC1)
                {
                    return Trigger{6.7499, 6.7499, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7418, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC4 < MAC5)
            {
                if (SEMC1 > SEMC3)
                {
                    if (MAL2 > SEMC2)
                    {
                        return Trigger{6.7498, 6.7498, nullptr, nullptr, true};
                    }
                    else if (MAL2 > UBC2)
                    {
                        if (SEMC1 > UBC1 && MAL2 > SEMC3)
                        {
                            return Trigger{6.7447, -6.7447, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < UBC1 && MAL2 < SEMC3)
                        {
                            return Trigger{6.7497, 6.7497, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > UBC1 && MAL2 < SEMC3)
                        {
                            return Trigger{6.7496, 6.7496, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < UBC1 && MAL2 > SEMC3)
                        {
                            return Trigger{6.7446, -6.7446, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.7417, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 > SEMC3 || MAL1 > SEMC3)
                    {
                        return Trigger{6.7495, 6.7495, StartRule_6_7495, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.7416, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 < MAC1)
                {
                    return Trigger{6.7494, 6.7494, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7445, -6.7445, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > MAC1 && SEMC3 > MAC1 && (SEMC2 > UBC1 || SEMC3 > UBC1) && (SEMC1 > SEMC2 || SEMC2 > SEMC3))
            {
                return Trigger{6.7493, 6.7493, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.7415, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.73)
        {
            if (UB2C5 > UB2C8 && UB2C8 > UB2C13 && SEMC5 > UBC5 && SEMC8 > UBC8 && SEMC13 > UBC13)
            {
                if ((C13_SEMTrend == 1.1 || C8_SEMTrend == 1.1 || C5_SEMTrend == 1.1) && (MAL2 > UBC2 || MAL1 > UBC2) && SEMC1 < UB2C5 && SEMC1 > UBC1 && MAL2 < UB2C8 && MAL2 < UB2C5)
                {
                    return Trigger{6.7399, 6.7399, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7319, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > UBC2 || MAL1 > UBC2)
            {
                if (MAL2 > SEMC4 && MAL2 > MAC1 && MAL1 > MAC1 && SEMC1 > MAC1)
                {
                    if (SEML1 < UBC1 && SEML2 < UBC1 && MAL3 < UBC1)
                    {
                        return Trigger{6.7398, 6.7398, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.7318, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 < SEMC4 && MAL2 < MAL1)
                {
                    return Trigger{6.7349, -6.7349, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7317, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 > UB2C8 && MAL2 > UB2C8)
            {
                if (SEMC1 > SEMC5 && SEMC1 < MAC1 && SEMC5 > UBC5)
                {
                    return Trigger{6.7397, 6.7397, nullptr, nullptr, true};
                }
                else if (SEMC5 < UBC5)
                {
                    return Trigger{6.7348, -6.7348, nullptr, nullptr, true};
                }
                else if (SEMC5 > UBC5 && SEMC1 > MAC1 && MAL2 < SEMC1)
                {
                    return Trigger{6.7347, -6.7347, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7346, -6.7346, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 < UBC5)
            {
                return Trigger{6.7345, -6.7345, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5 && SEMC1 > MAC1 && MAL2 < SEMC1)
            {
                return Trigger{6.7344, -6.7344, nullptr, nullptr, true};
            }
            else if (SEMC1 < MAC1 && SEMC1 > SEMC5 && SEMC5 > UBC5 && SEMC5 > SEMC8)
            {
                return Trigger{6.7396, 6.7396, StartRule_6_7396, nullptr, true};
            }
            else
            {
                return Trigger{6.7316, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.72)
        {
            if (SEMC5 >= MAC5)
            {
                if (SEML2 > SEMC5 || SEML1 > SEMC5 || SEMC1 > SEMC5)
                {
                    return Trigger{6.7299, 6.7299, nullptr, nullptr, true};
                }
                else if (SEML1 < SEMC1 || SEML2 < SEMC1)
                {
                    return Trigger{6.7249, -6.7249, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.7219, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.65)
        {
            if (MAC3 < MAC8 && MAC3 < UBC21 && MAC2 < MAC8 && MAC1 < MAC8)
            {
                if (SEMC1 > MAC1)
                {
                    return Trigger{6.6549, -6.6549, nullptr, nullptr, true};
                }
                else if (SEMC1 <= MAC1 && (MAL2 < SEMC3 || MAL2 < SEMC2))
                {
                    return Trigger{6.6548, -6.6548, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6519, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC5 && MAL2 > LBC5)
            {
                if (MAC3 < MAC8 && MAC3 < UBC21)
                {
                    if (MAL2 > SEMC5 && SEMC3 > SEMC5 && SEMC1 < MAC1)
                    {
                        return Trigger{6.6599, 6.6599, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6518, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC4 < MAC5 && SEMC3 < MAC5 && SEMC2 < MAC5)
                {
                    if (SEMC1 < MAC1 && MAL2 < MAC3)
                    {
                        return Trigger{6.6598, 6.6598, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > MAC1 && SEMC3 < MAC3 && MAL1 > MAC1 && MAL2 > MAC1 && MAL2 > SEMC3)
                    {
                        if (MAL2 < MAC3)
                        {
                            if (MAL2 > SEMC5 || SEMC1 > SEMC5)
                            {
                                return Trigger{6.6597, 6.6597, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6517, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 > MAC3 && SEMC3 > SEMC5)
                        {
                            return Trigger{6.6596, 6.6596, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.6516, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{6.6547, -6.6547, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.6546, -6.6546, nullptr, nullptr, true};
                }
            }
            else if (MAL2 <= LBC5)
            {
                if (MAL2 < LBC8)
                {
                    if (MAL2 > LB2C5)
                    {
                        return Trigger{6.6545, -6.6545, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6515, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC13 < UBC8 && SEMC8 < UBC8 && SEMC8 < SEMC13)
                {
                    return Trigger{6.6544, -6.6544, nullptr, nullptr, true};
                }
                else if (SEMC4 < LBC4)
                {
                    if (SEMC5 < LBC5)
                    {
                        return Trigger{6.6595, 6.6595, nullptr, nullptr, true};
                    }
                    else if (SEMC2 < LBC5 && SEMC3 < LBC5)
                    {
                        return Trigger{6.6594, 6.6594, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.6514, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC4 > LBC4)
                {
                    return Trigger{6.6543, -6.6543, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6513, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > MAC5)
            {
                return Trigger{6.6512, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.6511, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.64)
        {
            if (MAL2 > UBC21 && (MAL2 < MAC8 || MAL2 < MAC5))
            {
                if (SEMC1 > MAC1)
                {
                    if (SEML2 >= MAL2)
                    {
                        return Trigger{6.6449, -6.6449, nullptr, nullptr, true};
                    }

                    if (SEML2 < MAL2)
                    {
                        return Trigger{6.6448, -6.6448, StartRule_6_6448, nullptr, true};
                    }
                }

                if (SEMC1 <= MAC1)
                {
                    return Trigger{6.6447, -6.6447, StartRule_6_6447, nullptr, true};
                }
            }
            else if (SEMC8 < MAC13)
            {
                if (MAL2 < MAC13 && MAL2 < MAC1 && MAL2 < SEMC8)
                {
                    return Trigger{6.6446, -6.6446, nullptr, nullptr, true};
                }
                else if (SEMC13 < UBC8 && SEMC13 >= UBC13 && MAL2 > SEMC5 && MAL2 > MAC13)
                {
                    return Trigger{6.6499, 6.6499, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6419, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 >= UBC13)
            {
                if (MAL2 >= UBC21 && MAL2 > MAC8 && MAL2 > MAC5)
                {
                    if (MAL2 > UBC5)
                    {
                        return Trigger{6.6418, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 <= UBC5)
                    {
                        if (SEMC1 < MAC1)
                        {
                            return Trigger{6.6498, 6.6498, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < UBC1 && MAL1 > MAC1 && MAL2 > MAC1)
                        {
                            return Trigger{6.6497, 6.6497, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > UBC1)
                        {
                            return Trigger{6.6445, -6.6445, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.6417, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (MAL2 < UBC21)
                {
                    if (SEMC13 < UBC21)
                    {
                        return Trigger{6.6416, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC13 < UBC8)
                    {
                        if (MAL2 > SEMC5 && MAL2 > MAC13)
                        {
                            if (MAL2 < MAC5 && SEMC1 < MAC1)
                            {
                                return Trigger{6.6496, 6.6496, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6415, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{6.6444, -6.6444, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 <= MAC13)
                    {
                        if (MAL2 > LB2C5 && MAL2 < LB2C8)
                        {
                            if (SEMC5 < LBC5 && (MAL3 > SEMC1 || MAL2 > SEMC2))
                            {
                                return Trigger{6.6495, 6.6495, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6414, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC13 <= SEMC21)
                        {
                            if (SEMC5 > LBC5 && SEMC5 > LBC8 && SEMC5 > MAC13)
                            {
                                return Trigger{6.6494, 6.6494, nullptr, nullptr, true};
                            }
                            else if (SEMC5 < LBC5 && SEMC5 < LBC8 && SEMC5 < MAC13)
                            {
                                return Trigger{6.6493, 6.6493, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6413, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < LB2C5 || MAL2 < LB2C8)
                        {
                            return Trigger{6.6412, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC13 > SEMC21)
                        {
                            if (MAL2 < SEMC2 && MAL2 < SEMC5)
                            {
                                return Trigger{6.6443, -6.6443, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6411, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                    else if (MAL2 > LB2C5 && MAL2 < LB2C8)
                    {
                        if (MAL3 > SEMC1 || MAL2 > SEMC2)
                        {
                            return Trigger{6.6492, 6.6492, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.6409, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC5 > UBC21)
                    {
                        if (MAC5 < MAC8)
                        {
                            if (MAL2 > LBC5 && MAL2 < MAC5)
                            {
                                return Trigger{6.6442, -6.6442, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6408, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < MAC5 && MAL2 > LBC5)
                        {
                            if (SEMC1 <= MAC1 && SEMC2 < UBC2)
                            {
                                if ((MAC1 > MAC2 && MAC2 > MAC3) || (SEMC8 > UBC21 && SEMC5 < LBC5 && SEMC1 > SEMC5))
                                {
                                    return Trigger{6.6491, 6.6491, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{6.6407, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (SEMC1 > MAC1 || SEMC2 > UBC2)
                            {
                                return Trigger{6.6441, -6.6441, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{6.6406, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < LBC5)
                        {
                            if (SEMC5 < LBC5)
                            {
                                if (SEMC8 < UBC21)
                                {
                                    if (SEMC2 > SEMC4 || SEMC3 > SEMC4)
                                    {
                                        return Trigger{6.6489, 6.6489, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{6.6439, -6.6439, nullptr, nullptr, true};
                                    }
                                }
                                else if (SEMC3 > SEMC5)
                                {
                                    return Trigger{6.6488, 6.6488, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{6.6438, -6.6438, nullptr, nullptr, true};
                                }
                            }
                            else if (SEMC5 >= LBC5)
                            {
                                return Trigger{6.6405, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{6.6404, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{6.6403, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC13 < UBC13)
            {
                if (SEMC8 > MAC13)
                {
                    return Trigger{6.6487, 6.6487, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6437, -6.6437, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.56)
        {
            if (SEMC13 > UBC21 && SEMC13 > SEMC21)
            {
                if (MAL2 < SEMC2)
                {
                    return Trigger{6.5649, -6.5649, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5619, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < LB2C13 && MAL2 < LB2C21)
            {
                if (MAL2 < SEMC5)
                {
                    return Trigger{6.5648, -6.5648, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5618, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 < MAC13 && SEMC21 < MAC21)
            {
                if (MAL2 < SEMC3)
                {
                    return Trigger{6.5647, -6.5647, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5617, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < LB2C21)
            {
                if (MAL2 < SEMC3)
                {
                    return Trigger{6.5646, -6.5646, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5616, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC13 && SEMC5 > LBC5)
            {
                return Trigger{6.5645, -6.5645, nullptr, nullptr, true};
            }
            else if (SEMC3 < LB2C8 && MAL2 < MAC21)
            {
                return Trigger{6.5699, 6.5699, nullptr, nullptr, true};
            }
            else if (SEMC3 > LB2C8 && MAL2 > MAC21 && SEMC2 < LB2C8)
            {
                return Trigger{6.5698, 6.5698, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.5615, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.52)
        {
            if (MAC5 < MAC8)
            {
                if (SEMC5 > UBC5 && MAC1 > UBC5 && MAL2 > UBC5 && SEMC1 > MAC1)
                {
                    return Trigger{6.5249, -6.5249, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5219, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < UBC5)
            {
                if (SEMC3 >= UBC8)
                {
                    if (MAC2 < UBC5 && SEMC2 < MAC2)
                    {
                        return Trigger{6.5299, 6.5299, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.5248, -6.5248, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < UBC8)
                {
                    return Trigger{6.5218, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 > UBC8 && MAC2 > UBC5)
            {
                if (MAC1 >= MAC2 && MAL2 > UBC5)
                {
                    if (MAL2 > MAC1 && MAL1 > MAC1 && MAL3 > MAC1 && SEMC1 > MAC1 && SEML1 > MAC1 && SEML2 > MAC1)
                    {
                        return Trigger{6.5247, -6.5247, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.5298, 6.5298, nullptr, nullptr, true};
                    }
                }
                else if (MAC1 < MAC2 && SEMC2 < SEMC8 && SEMC1 < SEMC2 && SEMC1 < UBC5)
                {
                    return Trigger{6.5246, -6.5246, nullptr, nullptr, true};
                }
                else if (MAC1 > UBC5 && MAC2 > UBC5 && SEMC2 > SEMC8 && SEMC1 > UBC5 && SEMC2 > UBC5)
                {
                    return Trigger{6.5297, 6.5297, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5217, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 > UBC8 && MAC2 < UBC5)
            {
                if (MAL2 > UBC5 && MAL1 > UBC5 && MAC1 > UBC5 && SEMC1 < MAC1 && MAC1 > MAC2)
                {
                    return Trigger{6.5296, 6.5296, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5216, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 < UBC8 && MAC2 > UBC5)
            {
                if (SEMC8 > UBC8 && MAL2 < SEMC8)
                {
                    return Trigger{6.5295, 6.5295, nullptr, nullptr, true};
                }
                else if (SEMC5 > UBC5 && C5_SEMTrend == -0.1 && SEMC4 > UBC4 && C4_SEMTrend == -0.1 && SEMC3 > UBC3 && C3_SEMTrend == -0.1 && SEMC2 > UBC2 && C2_SEMTrend == -0.1 && C8_SEMTrend != -0.1 && SEMC8 > SEMC13 && MAL2 > SEMC8 && MAL2 > UBC8 && SEMC8 > UBC8)
                {
                    return Trigger{6.5245, -6.5245, nullptr, nullptr, true};
                }
                else if (SEMC8 > UBC8 && MAL2 > SEMC8)
                {
                    return Trigger{6.5244, -6.5244, nullptr, nullptr, true};
                }
                else if (SEMC8 < UBC8)
                {
                    return Trigger{6.5243, -6.5243, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5215, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC3 < UBC8 && MAC2 < UBC5)
            {
                if (MAC1 > UBC5 && SEMC1 > MAC1 && MAL2 > UBC5 && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC5 && SEMC2 < SEMC3 && SEMC3 < SEMC5)
                {
                    return Trigger{6.5242, -6.5242, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5214, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{6.5213, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.51)
        {
            if (MAL2 > UB2C13 && MAL2 > UB2C21 && MAC1 <= UB2C8)
            {
                return Trigger{6.5148, -6.5148, nullptr, nullptr, true};
            }
            else if (MAC5 > UBC13 && MAC8 > UBC21 && SEMC5 > MAC5 && SEMC8 > UBC8 && SEMC13 > UBC13 && SEMC21 > UBC21)
            {
                if (SEMC5 <= UBC5)
                {
                    return Trigger{6.5199, 6.5199, nullptr, nullptr, true};
                }
                else if (SEMC5 > UBC5)
                {
                    if (SEMC1 < MAC1)
                    {
                        return Trigger{6.5198, 6.5198, nullptr, StopRule_6_5198, true};
                    }
                    else
                    {
                        return Trigger{6.5119, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAC3 > UB2C21)
            {
                return Trigger{6.5197, 6.5197, nullptr, nullptr, true};
            }
            else if (MAC2 > UBC5)
            {
                if (SEMC1 < MAC1)
                {
                    return Trigger{6.5149, -6.5149, StartRule_6_5149, nullptr, true};
                }
                else
                {
                    return Trigger{6.5147, -6.5147, nullptr, nullptr, true};
                }
            }
            else if (LBC1 < MAC3)
            {
                return Trigger{6.5146, -6.5146, nullptr, nullptr, true};
            }
            else if (LB2C1 < MAC3)
            {
                return Trigger{6.5145, -6.5145, nullptr, nullptr, true};
            }
            else if (MAC2 < MAC3)
            {
                return Trigger{6.5144, -6.5144, nullptr, nullptr, true};
            }
            else if (MAC2 > MAC3 && MAC2 > MAC5)
            {
                if (SEMC5 > UB2C1)
                {
                    return Trigger{6.5143, -6.5143, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && SEMC2 > MAC1 && SEMC3 > MAC1 && SEMC4 > MAC1 && SEMC5 > MAC1)
                {
                    return Trigger{6.5142, -6.5142, nullptr, nullptr, true};
                }
                else if (SEMC1 < UBC3 || MAL1 < UBC3 || MAL2 < UBC3 || MAL3 < UBC3)
                {
                    if ((SEMC3 < UBC3 && SEMC1 < UBC3) || SEMC1 < SEMC3)
                    {
                        return Trigger{6.5141, -6.5141, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.5118, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC1 > UBC3 && MAL1 > UBC3 && MAL2 > UBC3 && SEMC1 < SEMC2 && (SEMC3 > UBC3 || SEMC3 > UBC5 || SEMC5 > UBC5))
                {
                    if (MAL1 > UBC2 || MAL2 > UBC2)
                    {
                        if (MAL2 > SEMC3)
                        {
                            return Trigger{6.5196, 6.5196, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.5117, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL1 < UBC2 && MAL2 < UBC2)
                    {
                        return Trigger{6.5195, 6.5195, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.5116, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC2 < MAC5 && MAC2 > MAC3)
            {
                if (LB2C1 < MAC5 && LBC1 < MAC5)
                {
                    if ((MAL2 > SEMC3 && SEMC3 > UBC3) || (C3_SEMTrend != -0.1 && SEMC3 > UBC3))
                    {
                        return Trigger{6.5194, 6.5194, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.5115, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 > MAC1)
                {
                    return Trigger{6.5139, -6.5139, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5138, -6.5138, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{6.5114, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.48)
        {
            if (SEMC8 < LBC8)
            {
                if (MAL2 > LBC5 && MAL2 > SEMC8)
                {
                    return Trigger{6.4899, 6.4899, nullptr, nullptr, true};
                }
                else if (MAL2 < LB2C5 || MAL2 < LB2C8)
                {
                    return Trigger{6.4898, 6.4898, nullptr, nullptr, true};
                }
                else if (MAL2 < LBC5 || MAL2 < SEMC8)
                {
                    return Trigger{6.4849, -6.4849, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4819, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < LBC5)
            {
                if (SEMC2 > LBC2 && SEMC3 > LBC3 && SEMC4 > LBC4)
                {
                    if (SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC4 < MAC4)
                    {
                        return Trigger{6.4897, 6.4897, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4818, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 <= LBC2 && SEMC3 <= LBC3 && SEMC4 <= LBC4 && MAL2 >= SEMC2)
                {
                    if (SEMC4 < MAC1)
                    {
                        if (MAL2 < MAC1)
                        {
                            return Trigger{6.4896, 6.4896, nullptr, nullptr, true};
                        }
                        else if (MAL2 > MAC1 && C1_SEMTrend != -0.1)
                        {
                            return Trigger{6.4895, 6.4895, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.4817, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{6.4848, -6.4848, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 < LBC2 && SEMC3 < LBC3 && SEMC4 < LBC4 && MAL2 < SEMC2)
                {
                    return Trigger{6.4847, -6.4847, nullptr, nullptr, true};
                }
                else if (MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC4 && MAL2 > SEMC5 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC4 < MAC4)
                {
                    if (MAL2 > MAC1 && SEMC1 > MAC1 && C1_SEMTrend != -0.1)
                    {
                        return Trigger{6.4894, 6.4894, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4816, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > LB2C8 && MAL2 > LB2C5)
                {
                    return Trigger{6.4846, -6.4846, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4815, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 >= LBC5)
            {
                if (SEMC1 > MAC1 && C1_SEMTrend != -0.1)
                {
                    return Trigger{6.4893, 6.4893, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && C1_SEMTrend == -0.1 && SEMC1 > UBC1 && MAL2 > MAL1 && MAL1 > MAC1 && SEML2 < MAL2)
                {
                    return Trigger{6.4892, 6.4892, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && C1_SEMTrend == -0.1 && MAL2 > MAL1 && MAL1 > MAC1 && SEML2 > MAL2 && MAL2 > SEMC2)
                {
                    return Trigger{6.4891, 6.4891, nullptr, nullptr, true};
                }
                else if (MAC1 > MAC3 && SEMC1 < MAC1 && MAL2 > SEMC3)
                {
                    return Trigger{6.4889, 6.4889, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4814, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.47)
        {
            if (C21_MajorTrend == -1 || MAC5 < MAC89)
            {
                if (MAL2 < MAC5 || MAC1 < MAC5)
                {
                    return Trigger{6.4799, 6.4799, nullptr, nullptr, true};
                }
                else
                {
                    if (MAL2 > MAL1)
                    {
                        return Trigger{6.4798, 6.4798, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4797, 6.4797, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAC3 < MAC5)
            {
                if (MAL2 < MAC5)
                {
                    if (MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && MAC4 < MAC5 && MAL2 < MAC1 && (MAL2 < MAC2 || MAL2 < MAC3 || MAL2 < MAC4 && SEMC1 < MAC2 && SEMC1 < MAC3 && SEMC1 < MAC4 && SEMC1 < LBC1 && SEMC2 > MAC2 && SEMC3 > MAC3) && SEMC2 > SEMC5 && SEMC3 > SEMC5 && MAL2 > MAC13 && MAL2 > MAC21)
                    {
                        return Trigger{6.4796, 6.4796, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > LBC1 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && MAL2 < SEMC2)
                    {
                        return Trigger{6.4749, -6.4749, nullptr, nullptr, true};
                    }
                    else if (SEMC2 < MAC2 && SEMC3 < MAC3 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > SEMC3 && MAL2 < SEMC2 && MAL2 < SEMC3)
                    {
                        return Trigger{6.4748, -6.4748, nullptr, nullptr, true};
                    }
                    else if (MAC1 > MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC4 > MAC4 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && SEMC2 < SEMC3 && SEMC2 < SEMC4)
                    {
                        return Trigger{6.4747, -6.4747, StartRule_6_4747, nullptr, true};
                    }
                    else if (MAL2 < MAC13 || MAL2 < MAC21 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && MAC4 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && MAL2 < SEMC2)
                    {
                        return Trigger{6.4746, -6.4746, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4719, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 > MAC5)
                {
                    if (cParam.L2_L1_MA_Conf == 1 && MAL2 > MAC1 && MAL1 > MAC1)
                    {
                        return Trigger{6.4795, 6.4795, nullptr, nullptr, true};
                    }
                    else if (SEMC1 < MAC1 && MAL1 > MAC1 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1 && MAL2 < MAC1 && MAL2 > SEMC4 && MAC1 > MAC5 && SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5)
                    {
                        return Trigger{6.4794, 6.4794, nullptr, nullptr, true};
                    }
                    else if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                    {
                        return Trigger{6.4745, -6.4745, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4718, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.4717, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{6.4716, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.46)
        {
            return Trigger{6.4619, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.45)
        {
            if (MAL2 > MAC2 && MAL2 < SEMC1 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < SEMC5 && SEMC1 > MAC1 && SEMC1 < SEMC5 && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4)
            {
                return Trigger{6.4549, -6.4549, StartRule_6_4549, nullptr, true};
            }
            else if (MAL2 < MAC3 && MAL2 < C2_MAC_SupRes && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC5)
            {
                if (cClose > MAC2 || cHigh >= MAC2)
                {
                    return Trigger{6.4548, -6.4548, StartRule_6_4548, nullptr, true};
                }
                else
                {
                    return Trigger{6.4547, -6.4547, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC2 && SEMC1 < MAC1 && MAL2 > SEMC1 && MAL2 > C2_MAC_SupRes && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4 && SEMC3 < SEMC5 && SEMC3 > MAC3 && SEMC4 > MAC4 && SEMC5 > MAC5 && SEMC4 < SEMC5)
            {
                return Trigger{6.4599, 6.4599, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC2 && SEMC1 < MAC1 && MAL2 > SEMC1 && MAL2 > MAC3 && MAL2 > LBC2 && C2_UBLB2_Dir == 1 && C3_UBLB1_Dir == -1 && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4 && SEMC3 < SEMC5 && SEMC4 > SEMC5)
            {
                return Trigger{6.4598, 6.4598, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.4519, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.44)
        {
            if (MAL2 > MAC5)
            {
                if (cParam.L2_L1_MA_Conf == 1 && MAL2 > MAC1 && MAL1 > MAC1)
                {
                    return Trigger{6.4499, 6.4499, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1 && MAL2 < MAC1 && MAL2 > SEMC4 && MAC1 > MAC5 && SEMC3 > SEMC4 && SEMC4 > SEMC5 && SEMC5 > MAC5)
                {
                    return Trigger{6.4498, 6.4498, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC5 && MAL1 > MAC5 && MAC1 > MAC5 && MAC2 > MAC5 && MAL2 < MAC1 && MAL2 > MAC2 && MAL2 > MAC3 && MAL2 > MAC4 && MAL1 < MAC1 && SEMC1 < MAC1 && SEMC1 > MAC2 && SEMC1 > MAC3 && SEMC1 > MAC4 && SEMC1 > MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC2 > MAC5 && SEMC3 > MAC5 && SEMC4 > MAC5 && SEMC1 > SEMC5 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && SEMC1 > SEMC4 && SEMC2 > SEMC4 && SEMC3 > SEMC4 && SEMC5 < UBC5 && SEMC4 < UBC4 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1)
                {
                    return Trigger{6.4497, 6.4497, nullptr, nullptr, true};
                }
                else if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                {
                    if (pC1_UBLB2_Dir == -1 || pL1_UBLB2_Dir == -1)
                    {
                        return Trigger{6.4449, -6.4449, nullptr, nullptr, true};
                    }
                    else if (MAL2 < MAC2)
                    {
                        return Trigger{6.4448, -6.4448, StartRule_6_4448, nullptr, true};
                    }
                    else if (SEMC2 > SEMC3)
                    {
                        return Trigger{6.4447, -6.4447, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.4446, -6.4446, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.4419, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 <= MAC5)
            {
                if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                {
                    return Trigger{6.4445, -6.4445, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4418, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.43)
        {
            if (MAC1 > MAC5 && SEMC1 < LBC1 && MAL2 > SEMC1 && MAC2 > MAC5 && MAC3 > MAC4 && MAC3 > MAC5 && MAC4 > MAC5)
            {
                return Trigger{6.4399, 6.4399, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.4319, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.42)
        {
            if (SEMC5 < SEMC8 && SEMC4 < SEMC5 && SEMC3 < SEMC4 && SEMC2 < SEMC3 && SEMC1 < LBC1)
            {
                return Trigger{6.4249, -6.4249, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC4 && MAL2 < MAC3 && (MAC1 > SEMC8 || MAC1 > SEMC13 || MAC1 > UBC13) && !(SEMC5 < SEMC8 && SEMC4 < SEMC5 && SEMC3 < SEMC4 && SEMC2 < SEMC3))
            {
                return Trigger{6.4299, 6.4299, nullptr, nullptr, true};
            }
            else if (SEMC13 < SEMC21 && SEMC13 < UBC13 && C13_SEMTrend == -0.1 && SEMC1 < LBC1)
            {
                return Trigger{6.4248, -6.4248, nullptr, nullptr, true};
            }
            else if (SEMC13 > SEMC21 && C1_SEMTrend != -0.1 && SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC5 > SEMC13 && SEMC3 > SEMC13 && MAC3 > SEMC13)
            {
                return Trigger{6.4298, 6.4298, nullptr, nullptr, true};
            }
            else if (SEMC8 > SEMC13 && MAC5 > UBC13 && SEMC8 > UBC13 && SEMC13 > UBC13 && SEMC5 < SEMC8 && SEMC5 > UBC5 && SEMC4 < SEMC8 && SEMC3 < SEMC8 && SEMC2 < SEMC8 && MAC1 < UBC5)
            {
                return Trigger{6.4297, 6.4297, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.4219, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.41)
        {
            if (MAL2 <= LBC5)
            {
                if (SEMC1 < MAC1 && SEMC8 < LBC5)
                {
                    return Trigger{6.4199, 6.4199, nullptr, nullptr, true};
                }
                else if (SEMC8 > LBC5)
                {
                    return Trigger{6.4149, -6.4149, nullptr, nullptr, true};
                }
                else if (SEMC1 > MAC1 && C1_SEMTrend == -0.1)
                {
                    return Trigger{6.4148, -6.4148, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4119, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC5 && MAL2 > LBC5)
            {
                if (SEMC3 > UBC3 && SEMC5 > SEMC8)
                {
                    return Trigger{6.4198, 6.4198, nullptr, nullptr, true};
                }
                else if (SEMC3 < UBC3 && SEMC5 < SEMC8)
                {
                    return Trigger{6.4147, -6.4147, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.4118, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{6.4117, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.38)
        {
            if (SEMC5 > UBC5 && MAL2 < SEMC3)
            {
                return Trigger{6.3849, -6.3849, nullptr, nullptr, true};
            }
            else if (MAL1 < UB2C5)
            {
                return Trigger{6.3848, -6.3848, nullptr, nullptr, true};
            }
            else if (MAL1 >= UB2C5)
            {
                if (SEMC5 <= UBC5)
                {
                    if (SEMC4 < UBC4)
                    {
                        return Trigger{6.3899, 6.3899, nullptr, nullptr, true};
                    }
                    else if (C3_SEMTrend == -0.1 && MAL2 < MAL1)
                    {
                        return Trigger{6.3847, -6.3847, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.3819, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 > UBC5)
                {
                    if (MAL2 > SEMC3 && SEMC3 < UB2C5 && MAL2 > SEMC8)
                    {
                        if (MAL2 >= UB2C4)
                        {
                            return Trigger{6.3818, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > SEMC2 && MAL3 > MAL2 && MAL2 > MAL1 && SEML2 < SEML1)
                        {
                            return Trigger{6.3898, 6.3898, nullptr, nullptr, true};
                        }
                        else if (SEML2 < SEML1 || MAL3 < MAL2 || MAL3 < MAL1 || MAL2 < MAL3)
                        {
                            return Trigger{6.3846, -6.3846, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{6.3817, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{6.3845, -6.3845, nullptr, nullptr, true};
                    }
                }
            }
        }

        if (basicTrigger == 6.37)
        {
            return Trigger{6.3749, -6.3749, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.36)
        {
            if (SEMC1 <= MAC1)
            {
                if (MAL2 < LBC5)
                {
                    return Trigger{6.3699, 6.3699, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC1 && MAL1 < MAC1)
                {
                    return Trigger{6.3698, 6.3698, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.3619, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > MAC1)
            {
                return Trigger{6.3649, -6.3649, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.35)
        {
            if (SEMC1 <= MAC1)
            {
                return Trigger{6.3599, 6.3599, nullptr, nullptr, true};
            }
            else if (SEMC1 > MAC1)
            {
                return Trigger{6.3519, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.29)
        { 

            
            
            


            if (SEMC5 < MAC5 && SEMC8 < MAC8)
            {
                if (C13_UBLB2_Dir == 1 && C21_UBLB1_Dir == 1)
                {
                    return Trigger{6.2999, 6.2999, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.2949, -6.2949, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > MAC5 && SEMC8 > MAC8)
            {
                return Trigger{6.2998, 6.2998, nullptr, nullptr, true};
            }

            
            
            
            
            
            
            else
            {
                return Trigger{6.2997, 6.2997, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.28)
        { 
            return Trigger{6.2899, 6.2899, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.27)
        { 

            
            
            
            
            

            if (MAL2 >= SEMC5)
            {
                if (MAL2 > SEMC13 && MAL2 > SEMC8)
                {
                    return Trigger{6.2799, 6.2799, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.2719, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < SEMC5)
            {
                if (MAL2 < SEMC13 && MAL2 < SEMC21
                && MAL2 < MAC1 && SEMC1 < MAC1)
                {
                    return Trigger{6.2749, -6.2749, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.2718, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.26)
        { 

            
            
            

            if (SEMC3 < MAC3)
            {
                return Trigger{6.2699, 6.2699, nullptr, nullptr, true};
            }
            else if (C3_SEMTrend != -0.1 && SEMC3 > MAC3)
            {
                return Trigger{6.2698, 6.2698, nullptr, nullptr, true};
            }
            else if (SEMC3 > MAC3)
            {
                if (MAL2 > UBC13)
                {
                    return Trigger{6.2649, -6.2649, nullptr, nullptr, true};
                }
                else if (MAL2 > SEMC8)
                {
                    if (MAL1 > UBC8 && MAL2 > UBC8 && MAL3 > UBC8)
                    {
                        return Trigger{6.2697, 6.2697, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.2619, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{6.2648, -6.2648, nullptr, nullptr, true};
                }
            }
        }


        if (basicTrigger == 7.87)
        {
            if (SEMC1 < SEMC4)
            {
                if (SEMC1 < SEMC2 && SEMC1 < SEMC3)
                {
                    if (SEMC2 < MAC2)
                    {
                        return Trigger{7.8799, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.8798, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC1 < SEMC2)
                {
                    return Trigger{7.8797, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.8796, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < SEMC3 && SEMC1 < SEMC2)
            {
                return Trigger{7.8795, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 < SEMC3)
            {
                return Trigger{7.8794, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.8791, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.85)
        {
            if (LB2C1 > UBC3)
            {
                return Trigger{7.8599, 0, nullptr, nullptr, true};
            }
            else if (LBC1 > UBH2)
            {
                return Trigger{7.8598, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.8519, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.81)
        {
            if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == 1)
            {
                if (MAC1 > MAC5 && (C4_UBLB2_Dir == 1 || C5_UBLB1_Dir == 1))
                {
                    return Trigger{4.8199, 0, nullptr, nullptr, true};
                }
                else if (MAL3 < LB2C2)
                {
                    return Trigger{4.8198, 0, nullptr, nullptr, true};
                }
                else if (SEMC1 < LB2C2)
                {
                    if (LB2C4 < LB2C5)
                    {
                        return Trigger{4.8197, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.8196, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.8195, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == -1)
            {
                return Trigger{4.8194, 0, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == -1)
            {
                return Trigger{4.8193, 0, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == 1)
            {
                return Trigger{4.8192, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.8191, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.79)
        {
            if (MAL2 > SEMC5)
            {
                return Trigger{4.7999, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.7998, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.19)
        {
            if (SEMC3 < LB2C5)
            {
                return Trigger{6.1999, 0, nullptr, nullptr, true};
            }
            else if (SEMC3 > SEMC5 && SEMC3 > LB2C8)
            {
                return Trigger{6.1998, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.1997, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.66)
        {
            if (SEMC13 < SEMC21)
            {
                if (SEMC5 < MAC5 && SEMC5 < SEMC13)
                {
                    if (SEMC13 < LBC3)
                    {
                        return Trigger{4.6699, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.6698, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAC5 < LBC89 && SEMC89 < LBC89 && SEMC21 > SEMC89)
                {
                    if (SEMC5 > SEMC8)
                    {
                        return Trigger{4.6697, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.6696, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.6695, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC21 > SEMC89 && SEMC89 < LBC89)
            {
                return Trigger{4.6694, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.6693, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.64)
        {
            if (SEMC5 > SEMC8 && SEMC5 < MAC5 && MAL2 > SEMC5)
            {
                return Trigger{4.6499, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC21 && MAC5 > SEMC21 && SEMC21 > MAC21 && SEMC1 < MAC1 && SEMC5 < UBC1 && MAC1 > LBC5)
            {
                return Trigger{4.6498, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 > SEMC8 && SEMC5 > MAC5 && SEMC2 > SEMC3 && SEMC3 > SEMC4 && MAL2 > SEMC5)
            {
                return Trigger{4.6497, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.6449, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.63)
        {
            return Trigger{4.6399, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.61)
        {
            return Trigger{4.6199, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.58)
        {
            return Trigger{4.5899, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.55)
        {
            if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == -1)
            {
                if (SEMC13 < MAC3 && SEMC13 < LBC13 && MAC3 < LBC13)
                {
                    return Trigger{4.5599, 0, nullptr, nullptr, true};
                }
                else if (C1_MAC_Pivot_Trend == 1)
                {
                    return Trigger{4.5598, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.5597, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == 1)
            {
                if (C1_MAC_Pivot_Trend == 1)
                {
                    if (MAC2 > MAC3)
                    {
                        return Trigger{4.5596, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.5595, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.5594, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1 && C3_C13_Flag_Trend_Lower == 1)
            {
                return Trigger{4.5593, 0, nullptr, nullptr, true};
            }
            else if (C5_C21_Flag_Trend_Lower == 1 && C3_C13_Flag_Trend_Lower == -1)
            {
                return Trigger{4.5592, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.18)
        {
            if (C13_UBLB2_Dir == 1 || C21_UBLB2_Dir == 1)
            {
                return Trigger{4.1894, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 < MAC2 || SEMC3 < MAC3 || SEMC4 < MAC4 || SEMC5 < MAC5)
            {
                return Trigger{4.1889, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > UB2C21 && MAC2 > UB2C21)
            {
                return Trigger{4.1899, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > UB2C21 || MAC2 > UB2C21)
            {
                if (MAC2 > UB2C21)
                {
                    return Trigger{4.1898, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1897, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < MAC2)
            {
                return Trigger{4.1891, 0, nullptr, nullptr, true};
            }
            else if (LBC1 > UBC3)
            {
                return Trigger{4.1896, 0, nullptr, nullptr, true};
            }
            else if (LBC1 > UBC4)
            {
                if (C13_UBLB2_Dir == 1 || C21_UBLB2_Dir == 1)
                {
                    return Trigger{4.1894, 0, nullptr, nullptr, true};
                }
                else if (SEMC4 > SEMC5 && SEMC3 > SEMC4 && (SEML2 < LBC1 || SEML1 < LBC1 || SEMC1 < LBC1))
                {
                    return Trigger{4.1895, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1891, 0, nullptr, nullptr, true};
                }
            }
            else if (LBC1 > UBC5)
            {
                if (SEMC1 < MAC2)
                {
                    return Trigger{4.1893, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1892, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.1818, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.26)
        {
            if (SEMC13 < MAC13)
            {
                return Trigger{4.2699, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC13)
            {
                return Trigger{4.2698, 0, nullptr, nullptr, true};
            }
            else if (MAL2 >= SEMC13)
            {
                return Trigger{4.2697, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.13)
        {
            return Trigger{4.1397, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.11)
        {
            if (C21_UBLB2_Dir == 1)
            {
                if (SEMC5 > UBC5)
                {
                    if (MAL2 > UBC5)
                    {
                        if ((SEMC1 < SEMC5 || SEMC2 < SEMC5 || SEMC3 < SEMC5 || SEMC4 < SEMC5) && (MAL2 > SEMC5 || MAL2 > SEMC4) && SEMC2 > SEMC3 && SEMC3 > SEMC4)
                        {
                            return Trigger{4.1199, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > SEMC5 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && MAL2 < SEMC1)
                        {
                            return Trigger{4.1149, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 < SEMC5 && MAL2 < SEMC4 && MAL2 < SEMC1 && MAL2 < SEMC13)
                        {
                            return Trigger{4.1148, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.1119, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 <= UBC5)
                    {
                        if (MAC1 < UBC5 && SEMC2 < UBC5 && SEMC3 < UBC5 && SEMC4 < UBC5 && SEMC1 < MAC1)
                        {
                            return Trigger{4.1198, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < UBC5 && (SEMC1 > UBC5 || SEMC2 > UBC5 || SEMC3 > UBC5 || SEMC4 > UBC5) && (SEMC2 < UBC5 || SEMC3 < UBC5 || SEMC4 < UBC5) && SEMC2 > LBC2 && MAL2 > LBC2 && MAL2 > MAC3)
                        {
                            return Trigger{4.1197, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < UBC5 && SEMC2 > UBC5 && SEMC3 > UBC5 && SEMC4 > UBC5 && MAL2 > SEMC1 && SEMC1 < MAC1 && MAL2 > MAC2 && MAL2 > MAC3)
                        {
                            return Trigger{4.1196, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 > UBC5)
                        {
                            return Trigger{4.1147, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < UBC5 && (SEMC1 > UBC5 || SEMC2 > UBC5 || SEMC3 > UBC5 || SEMC4 > UBC5) && MAL2 < LBC2)
                        {
                            return Trigger{4.1146, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < UBC5 && (SEMC2 > UBC5 || SEMC3 > UBC5 || SEMC4 > UBC5) && (SEMC2 < UBC5 || SEMC3 < UBC5 || SEMC4 < UBC5) && MAL2 < SEMC2)
                        {
                            return Trigger{4.1145, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.1118, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (SEMC5 < MAC5)
                {
                    if (SEMC1 > MAC1)
                    {
                        return Trigger{4.1195, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.1117, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC5 >= MAC5 && SEMC5 <= UBC5)
                {
                    if (SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC4 > MAC4)
                    {
                        return Trigger{4.1194, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC1 < MAC1 && SEMC2 < MAC2 && SEMC3 < MAC3 && SEMC4 < MAC4 && SEMC5 > MAC5 && MAL2 > MAC8)
                    {
                        return Trigger{4.1191, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC3 < MAC3 && SEMC4 < MAC4 && SEMC2 > MAC2 && MAL2 < SEMC2)
                    {
                        return Trigger{4.1144, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{4.1189, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{4.1115, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 4.12)
        {
            if (UBC13 < MAC21)
            {
                return Trigger{4.1298, 0, nullptr, nullptr, true};
            }
            else if (UB2C13 < UBC21)
            {
                return Trigger{4.1297, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.09)
        {
            if (SEMC5 >= MAC5 && SEMC5 < UBC5)
            {
                return Trigger{4.0999, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5)
            {
                return Trigger{4.0998, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 < MAC5)
            {
                return Trigger{4.0997, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0996, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.79)
        {
            if (MAC2 > UBC5 && MAC1 > UBC5)
            {
                return Trigger{7.7999, 0, nullptr, nullptr, true};
            }
            else if (MAC2 < UBC5 && MAC1 > UBC5)
            {
                return Trigger{7.7998, 0, nullptr, nullptr, true};
            }
            else if (MAC2 > UBC5 && MAC1 < UBC5)
            {
                if (SEMC2 < MAC2)
                {
                    return Trigger{7.7992, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7991, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.7996, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.78)
        {
            if (SEMC1 > UB2C5 || SEMC2 > UB2C5 || SEMC3 > UB2C5)
            {
                if (SEMC5 > maximum(UB2C13, UB2C21) && SEMC5 > UBC5)
                {
                    return Trigger{7.7899, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7898, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC8 < UBC8 && SEMC13 < UBC13 && SEMC21 < UBC21)
            {
                return Trigger{7.7897, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 < UBC8 && SEMC13 < UBC13)
            {
                return Trigger{7.7896, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 < UBC8)
            {
                return Trigger{7.7895, 0, nullptr, nullptr, true};
            }
            else if (SEMC13 < UBC13)
            {
                return Trigger{7.7894, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.7893, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.75)
        {
            if (MAL2 > SEMC21)
            {
                if (C5_SEMTrend != -0.1)
                {
                    if (SEMC5 <= UBC5)
                    {
                        if (SEMC2 > SEMC3)
                        {
                            return Trigger{7.7599, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7519, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 > UBC5)
                    {
                        if (SEMC3 > SEMC4)
                        {
                            return Trigger{7.7598, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.7518, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (C5_SEMTrend == -0.1)
                {
                    return Trigger{7.7597, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 > UBC13)
            {
                if (SEMC5 > UBC5 && MAC1 > UBC5 && MAL2 > UBC5)
                {
                    return Trigger{7.7596, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 < UBC5 || MAC1 < UBC5 || MAL2 < UBC5)
                {
                    if (SEMC2 < MAC2 && SEMC3 > MAC3 && MAC1 > MAC5)
                    {
                        return Trigger{7.7595, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7594, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (SEMC8 > SEMC13)
            {
                if (MAL2 > SEMC8 || MAL2 > SEMC13)
                {
                    if (SEMC1 < MAC1)
                    {
                        return Trigger{7.7593, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7592, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.7591, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5)
            {
                if (MAL2 > UBC5 && MAC1 > UBC5)
                {
                    return Trigger{7.7587, 0, nullptr, nullptr, true};
                }
                else if (MAL2 < UBC5 && MAC1 < UBC5)
                {
                    if (MAL2 < SEMC2)
                    {
                        return Trigger{7.7549, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.7548, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{7.7516, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC13 < UBC13 && SEMC5 < UBC5)
            {
                if (MAL2 < MAC21)
                {
                    return Trigger{7.7584, 0, nullptr, nullptr, true};
                }
                else if (MAL2 < MAC13)
                {
                    return Trigger{7.7581, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.7577, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.73)
        {
            if (C5_C13_S_Cont_MAC < 0 && cParam.C3UB2_C3MAC == -1)
            {
                return Trigger{7.7399, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.7396, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.39)
        {
            if (SEMC21 < LBC21 && SEMC13 < LBC13 && MAC21 > MAC89 && SEMC34 < LBC34)
            {
                if (SEMC13 > SEMC21)
                {
                    return Trigger{7.3999, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.3949, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC21 < LBC21 && SEMC13 > LBC13 && SEMC13 < MAC13 && SEMC13 > SEMC21)
            {
                return Trigger{7.3998, 0, nullptr, nullptr, true};
            }
            else if (SEMC55 > MAC55 && SEMC89 > MAC89)
            {
                return Trigger{7.3997, 0, nullptr, nullptr, true};
            }
            else if (SEMC55 < MAC55 && SEMC89 > MAC89)
            {
                return Trigger{7.3996, 0, nullptr, nullptr, true};
            }
            else if (SEMC55 > MAC55 && SEMC89 < MAC89)
            {
                return Trigger{7.3995, 0, nullptr, nullptr, true};
            }
            else if (SEMC55 < MAC55 && SEMC89 < MAC89)
            {
                return Trigger{7.3994, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.3993, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.38)
        {
            if (SEMC13 > SEMC21)
            {
                return Trigger{7.3849, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.3898, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.37)
        {
            if (MAC1 > UBC13)
            {
                return Trigger{7.3799, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > MAC21)
            {
                return Trigger{7.3792, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 > UBC8 && SEMC5 > UBC5 && (MAC1 > UBC8 || MAC1 > UBC5 || MAC1 > MAC3))
            {
                return Trigger{7.3798, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 > MAC8 && SEMC5 > MAC5 && SEMC8 < UBC8 && SEMC5 < UBC5 && C5_SEMTrend != -0.1 && C8_SEMTrend != -0.1 && MAL2 > SEMC5 && MAL2 > SEMC8)
            {
                return Trigger{7.3797, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 > MAC8)
            {
                if (MAL2 >= SEMC8)
                {
                    return Trigger{7.3796, 0, nullptr, nullptr, true};
                }
                else if (MAL2 < SEMC8)
                {
                    if (MAL2 > SEMC3 && MAL2 > SEMC5)
                    {
                        return Trigger{7.3795, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.3749, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (MAL2 < MAC1 && MAL1 < MAC1 && ((MAL2 < SEMC3 && MAL2 < SEMC5) || (MAL2 < SEMC2 && MAL2 < SEMC3)))
            {
                return Trigger{7.3748, 0, nullptr, nullptr, true};
            }
            else if (MAC21 < MAC89)
            {
                if (SEMC8 > MAC8 && MAL2 > LBC5 && MAL2 > SEMC13)
                {
                    return Trigger{7.3793, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.3747, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.31)
        {
            if (MAL2 < MAC21 && MAL2 > SEMC21)
            {
                return Trigger{7.3199, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC21)
            {
                return Trigger{7.3198, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC21 && MAL2 < MAC21 && MAL2 < LBC5)
            {
                return Trigger{7.3197, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < LBC21)
            {
                return Trigger{7.3196, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.3195, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.33)
        {
            if (MAL2 < SEMC13)
            {
                return Trigger{7.3349, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 < UBC21)
            {
                if (SEMC13 > MAC3)
                {
                    return Trigger{7.3399, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.3398, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > UB2C21)
            {
                if (SEMC1 < MAC1)
                {
                    return Trigger{7.3397, 0, nullptr, nullptr, true};
                }
                else if ((SEMC2 < MAC2) || (SEMC2 < MAC2 && C2_SEMTrend != 0))
                {
                    return Trigger{7.3396, 0, nullptr, nullptr, true};
                }
                else if (MAL2 > SEMC8 && SEMC5 > SEMC8 && SEMC3 > SEMC8 && SEMC2 > SEMC8 && SEMC1 > SEMC8)
                {
                    return Trigger{7.3395, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.3394, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC3)
            {
                return Trigger{7.3393, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.3386, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.27)
        {
            return Trigger{7.2796, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.09)
        {
            if (SEMC13 > MAC13 && SEMC21 > LBC21 && SEMC21 < UBC21 && (SEMC21 < SEMC89 || SEMC21 < SEMC55) && MAC21 > MAC89 && SEMC13 > SEMC21 && SEMC89 < UBC21 && SEMC55 < UBC21 && SEMC34 < UBC21 && SEMC89 > MAC21 && SEMC55 > MAC21)
            {
                return Trigger{7.0991, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < LB2C5)
            {
                return Trigger{7.0919, 0, nullptr, nullptr, true};
            }
            else if (C13_SEMTrend == -0.1)
            {
                if (MAL2 > UBC13)
                {
                    return Trigger{7.0999, 0, nullptr, nullptr, true};
                }
                else if (MAL2 > UBC21)
                {
                    return Trigger{7.0998, 0, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC13)
                {
                    if (SEMC5 > MAC5)
                    {
                        if (MAL2 > SEMC5 && SEMC5 < UBC5)
                        {
                            return Trigger{7.0997, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 < MAC5 && MAL2 < SEMC5 && MAL2 < MAC1)
                        {
                            return Trigger{7.0949, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.0919, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 <= MAC5)
                    {
                        if (SEMC1 > MAC1 && MAL2 < MAC5 && MAL2 < MAC8)
                        {
                            return Trigger{7.0948, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC5 < LBC5)
                        {
                            return Trigger{7.0996, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC4 < LBC4)
                        {
                            return Trigger{7.0995, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC3 < LBC3)
                        {
                            return Trigger{7.0994, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC2 < LBC2)
                        {
                            return Trigger{7.0993, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 < MAC5 && MAL2 < MAC8)
                        {
                            return Trigger{7.0947, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.0918, 0, nullptr, nullptr, true};
                        }
                    }
                }
                else if (MAL2 <= MAC13)
                {
                    if (SEMC5 < LBC5)
                    {
                        if (SEMC8 >= MAC8)
                        {
                            return Trigger{7.0992, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC8 < MAC8)
                        {
                            return Trigger{7.0946, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{7.0917, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < MAC5 && MAL2 < MAC8 && MAL2 < SEMC5)
                    {
                        return Trigger{7.0945, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0916, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (C13_SEMTrend != -0.1)
            {
                if (C5_SEMTrend == -0.1)
                {
                    return Trigger{7.0944, 0, nullptr, nullptr, true};
                }
                else if (C3_SEMTrend == -0.1)
                {
                    return Trigger{7.0989, 0, nullptr, nullptr, true};
                }
                else if (C2_SEMTrend == -0.1)
                {
                    return Trigger{7.0988, 0, nullptr, nullptr, true};
                }
                else if (MAL2 > MAC13)
                {
                    if (SEMC2 > MAC2 && SEMC1 > MAC1)
                    {
                        return Trigger{7.0943, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{7.0986, 0, nullptr, nullptr, true};
                    }
                }
                else if (MAL2 <= MAC13)
                {
                    return Trigger{7.0985, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 7.72)
        {
            return Trigger{7.7296, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.08)
        {
            return Trigger{7.0899, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.02)
        {
            if (MAL2 > MAC1 && MAL1 > MAC1 && SEMC1 > MAC1 && SEMC3 > SEMC5)
            {
                return Trigger{7.0299, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.0246, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.03)
        {
            return Trigger{7.0399, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.78)
        {
            return Trigger{6.7899, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.71)
        {
            return Trigger{6.7199, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.69)
        {
            if (SEMC5 < MAC5)
            {
                if (SEMC5 < LBC5 && SEMC3 < LB2C5)
                {
                    return Trigger{6.6999, 0, nullptr, nullptr, true};
                }
                else if (SEML2 > SEMC5 || SEML1 > SEMC5 || SEMC1 > SEMC5)
                {
                    return Trigger{6.6997, 0, nullptr, nullptr, true};
                }
                else if (SEML1 < SEMC1 || SEML2 < SEMC1)
                {
                    return Trigger{6.6948, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.6918, 0, nullptr, nullptr, true};
                }
            }
        }

        if (basicTrigger == 6.68)
        {
            return Trigger{6.6899, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.67)
        {
            return Trigger{6.6799, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.63)
        {
            return Trigger{6.6399, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.62)
        {
            return Trigger{6.6299, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.61)
        {
            return Trigger{6.6199, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.59)
        {
            return Trigger{6.5999, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.58)
        {
            return Trigger{6.5899, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.57)
        {
            if (MAC8 < LBC21 || MAC5 < LBC21)
            {
                if (MAC3 < LBC21)
                {
                    return Trigger{6.5749, 0, nullptr, nullptr, true};
                }
                else if (MAC3 >= LBC21)
                {
                    return Trigger{6.5799, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC8 < LBC21 || MAC5 < LBC21)
            {
                return Trigger{6.5798, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC2)
            {
                if (SEMC3 < MAC5 && SEMC3 < SEMC5)
                {
                    return Trigger{6.5797, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.5796, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 > MAC5 && SEMC3 > SEMC5)
            {
                return Trigger{6.5795, 0, nullptr, nullptr, true};
            }
            else if (SEMC3 > MAC5 || SEMC3 > SEMC5)
            {
                return Trigger{6.5794, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.5793, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.55)
        {
            if (LB2C1 > MAC2)
            {
                return Trigger{6.5599, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.5519, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.54)
        {
            if (MAL2 > UB2C13 && MAL2 > UB2C21)
            {
                return Trigger{6.5499, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5 && SEMC5 > SEMC8)
            {
                return Trigger{6.5498, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5 && SEMC5 < SEMC8)
            {
                return Trigger{6.5497, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.5496, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.39)
        {
            if (MAC1 > UB2C8)
            {
                return Trigger{6.3949, 0, nullptr, nullptr, true};
            }
            else if (LB2C1 > MAC2)
            {
                return Trigger{6.3998, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UB2C8)
            {
                return Trigger{6.3997, 0, nullptr, nullptr, true};
            }
            else if (MAL1 < SEMC5)
            {
                return Trigger{6.3996, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.3995, 0, nullptr, nullptr, true};
            }
        }


        if (basicTrigger == 6.34)
        {
            
            
            

            if (SEMC13 > MAC13)
            {
                return Trigger{6.3499, 0, nullptr, nullptr, true};
            }
            else if (MAC21 < LBC89)
            {
                return Trigger{6.3498, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 < LBC89)
            {
                return Trigger{6.3497, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 < LBC13 && SEMC13 < LBC13)
            {
                return Trigger{6.3496, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 < LBC13 && SEMC13 > LBC13)
            {
                return Trigger{6.3495, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 > LBC13 && SEMC21 < LBC21)
            {
                return Trigger{6.3494, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 > LBC21 && SEMC13 > LBC13)
            {
                return Trigger{6.3493, 0, nullptr, nullptr, true};
            }
            else if (SEMC21 > LBC21 && SEMC13 < LBC13)
            {
                return Trigger{6.3449, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{6.3492, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.33)
        {
            return Trigger{6.3397, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.32)
        {
            
            
            

            if (C5_SEMTrend == -0.1)
            {
                return Trigger{6.3299, 0, nullptr, nullptr, true};
            }
            else if (C5_SEMTrend != -0.1 && SEMC5 > MAC5)
            {
                return Trigger{6.3298, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 < MAC5)
            {
                return Trigger{6.3297, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.31)
        {
            if (SEMC2 <= MAC2)
            {
                return Trigger{6.3199, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 > MAC2)
            {
                return Trigger{6.3197, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.25)
        {
            
            
            

            if ((MAL2 > SEMC8 || MAL1 > SEMC8)
                && MAL2 < UBC5 && MAL2 < UBC8 && MAL2 < UBC13)
            {
                if (MAL2 < MAC2)
                {
                    if (SEMC5 < MAC8)
                    {
                        return Trigger{6.2599, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 > LBC3 && SEMC2 > LBC3)
                    {
                        return Trigger{6.2598, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{6.2519, 0, nullptr, nullptr, true};
                    }
                }
                else if (C3_SEMTrend != -0.1 && SEMC3 > MAC3)
                {
                    return Trigger{6.2597, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.2596, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 < MAC5 && MAL2 < MAC8 && MAL2 < MAC13 && MAL2 < MAC21)
            {
                return Trigger{6.2549, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC8 && MAL1 < SEMC8)
            {
                if (SEMC3 > LBC3)
                {
                    return Trigger{6.2548, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{6.2518, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > UBC5 && MAL2 > UBC8 && MAL2 > UBC13)
            {
                return Trigger{6.2595, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC5 && SEMC5 < UBC5
                && MAL2 < SEMC21 && SEMC21 > UBC21 && SEMC21 > UBC5)
            {
                return Trigger{6.2547, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UBC5 && SEMC5 > UBC5
                && MAL2 < SEMC13 && SEMC13 > UBC13
                && MAL2 < SEMC5 && SEMC21 < UBC21)
            {
                return Trigger{6.2546, 0, nullptr, nullptr, true};
            }
            
            
            
            
            else
            {
                return Trigger{6.2517, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 6.24)
        {
            return Trigger{6.2498, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.23)
        {
            return Trigger{6.2398, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.22)
        {
            return Trigger{6.2298, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.21)
        {
            return Trigger{6.2198, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.53)
        {
            return Trigger{6.5397, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 6.49)
        {
            return Trigger{6.4997, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.07)
        {
            if (MAC3 < MAC13)
            {
                return Trigger{7.0799, 0, nullptr, nullptr, true};
            }
            else if (C3_SEMTrend == -0.1)
            {
                return Trigger{7.0798, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.0796, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.44)
        {
            return Trigger{4.4499, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 7.71)
        {
            if (MAL2 > SEMC8)
            {
                return Trigger{7.7199, 0, nullptr, nullptr, true};
            }
            else if (MAL2 <= SEMC8)
            {
                return Trigger{7.7196, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.56)
        {
            if (MAL2 > MAC13 && MAL2 > MAC21)
            {
                return Trigger{7.5699, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > MAC13)
            {
                return Trigger{7.5698, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.5697, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.68)
        {
            if (SEMC1 > UB2C3)
            {
                return Trigger{7.6897, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 > UB2C3)
            {
                return Trigger{7.6896, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UB2C5)
            {
                return Trigger{7.6895, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6894, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.67)
        {
            if (SEMC1 < MAC1)
            {
                if (SEMC5 > UBC5 && SEMC8 > UBC8 && SEMC5 > SEMC8)
                {
                    return Trigger{7.6799, 0, nullptr, nullptr, true};
                }
                else if (SEMC2 > UB2C4)
                {
                    return Trigger{7.6798, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6797, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC2 > UB2C3)
            {
                return Trigger{7.6796, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 > UB2C4)
            {
                if (SEMC1 > UBC1)
                {
                    return Trigger{7.6795, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6794, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 > UBC1)
            {
                if (SEMC5 > UBC5 && SEMC2 < UB2C4)
                {
                    return Trigger{7.6793, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6792, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > UBC5)
            {
                return Trigger{7.6791, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6789, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.66)
        {
            if (SEMC2 < SEMC3)
            {
                if (SEMC1 > MAC1 && pC1_UBLB1_Dir == -1 && MAC1 > SEMC5)
                {
                    return Trigger{7.6699, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{7.6698, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC1 < UBC1 && SEMC5 < UBC5)
            {
                return Trigger{7.6696, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 < MAC1)
            {
                return Trigger{7.6695, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > SEMC4)
            {
                if (pC1_UBLB1_Dir == -1)
                {
                    return Trigger{7.6694, 0, nullptr, nullptr, true};
                }

                if (pC1_UBLB1_Dir == -1)
                {
                    return Trigger{7.6693, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{7.6692, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 7.64)
        {
            if (C21_UBLB2_Dir == 1)
            {
                return Trigger{7.6499, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{7.6498, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.04)
        {
            if (SEMC2 < LB2C4)
            {
                return Trigger{4.0499, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > MAC5)
            {
                return Trigger{4.0492, 0, nullptr, nullptr, true};
            }
            else if (MAC4 > MAC5 || MAC2 > MAC5 || MAC3 > MAC5)
            {
                if (SEMC13 > SEMC21)
                {
                    return Trigger{4.0498, 0, nullptr, nullptr, true};
                }
                else if (SEMC13 <= SEMC21)
                {
                    if (SEMC13 > UBC13 && SEMC21 > UBC21 && MAL2 < SEMC5 && SEMC3 < SEMC4 && SEMC3 < SEMC5 && SEMC2 < SEMC4 && SEMC2 < SEMC5)
                    {
                        return Trigger{4.0497, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC13 < UBC13 && MAC8 < MAC13)
                    {
                        if (MAL2 > SEMC13 && SEMC1 > SEMC13 && SEMC2 > SEMC13 && SEMC3 > SEMC13)
                        {
                            return Trigger{4.0496, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC1 < UBC8 && SEMC2 < UBC8 && SEMC3 < UBC8 && SEMC4 < UBC8 && SEMC5 < UBC8 && SEMC13 < UBC8 && SEMC21 < UBC8)
                        {
                            return Trigger{4.0495, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 < SEMC13 && SEMC1 < SEMC13 && SEMC2 < SEMC13 && SEMC3 < SEMC13)
                        {
                            return Trigger{4.0495, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{4.0494, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{4.0493, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (C21_UBLB2_Dir == 1 && SEMC13 > UBC13)
            {
                return Trigger{4.0492, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.0491, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.24)
        {
            if (SEMC3 > UB2C13 || SEMC2 > UB2C13 || SEMC4 > UB2C13 || SEMC5 > UB2C13)
            {
                return Trigger{4.2499, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UB2C21)
            {
                return Trigger{4.2498, 0, nullptr, nullptr, true};
            }
            else if (SEMC3 > UB2C21 && SEMC2 > UB2C21 && SEMC4 > UB2C21 && SEMC5 > UB2C21)
            {
                return Trigger{4.2497, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < SEMC13 && MAL2 < UB2C21)
            {
                if (MAL2 < SEMC21)
                {
                    return Trigger{4.2496, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.2495, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.2494, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.23)
        {
            if (MAC5 < MAC89)
            {
                return Trigger{4.2399, 0, nullptr, nullptr, true};
            }
            else if (C21_Pivot_Status < 0)
            {
                return Trigger{4.2398, 0, nullptr, nullptr, true};
            }
            else if (C13_Pivot_Status < 0)
            {
                return Trigger{4.2397, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.2396, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.21)
        {
            if (UB2C13 < UB2C21)
            {
                return Trigger{4.2199, 0, nullptr, nullptr, true};
            }
            else if (SEMC13 < SEMC21)
            {
                return Trigger{4.2198, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.2194, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.16)
        {
            if (C3_C13_Flag_Trend_Lower == -1 && C5_C21_Flag_Trend_Lower == -1)
            {
                return Trigger{4.1699, 0, nullptr, nullptr, true};
            }
            else if (C3_C13_Flag_Trend_Lower == 1 && C5_C21_Flag_Trend_Lower == 1)
            {
                return Trigger{4.1698, 0, nullptr, nullptr, true};
            }
            else if (C3_C13_Flag_Trend_Lower == -1 && C5_C21_Flag_Trend_Lower == 1)
            {
                return Trigger{4.1697, 0, nullptr, nullptr, true};
            }
            else if (C3_C13_Flag_Trend_Lower == 1 && C5_C21_Flag_Trend_Lower == -1)
            {
                return Trigger{4.1696, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.15)
        {
            if (MAC1 > UB2C21 && MAC2 < UB2C21)
            {
                if (SEMC1 > MAC1)
                {
                    return Trigger{4.1599, 0, nullptr, nullptr, true};
                }
                else if (SEMC1 <= MAC1)
                {
                    return Trigger{4.1598, 0, nullptr, nullptr, true};
                }
            }
            else if (MAC1 < UB2C21 && MAC2 > UB2C21)
            {
                return Trigger{4.1595, 0, nullptr, nullptr, true};
            }
            else if (MAC1 > UB2C21 && MAC2 > UB2C21)
            {
                if (LBC2 > UB2C21)
                {
                    return Trigger{4.1594, 0, nullptr, nullptr, true};
                }
                else if (SEMC2 < MAC2)
                {
                    return Trigger{4.1593, 0, nullptr, nullptr, true};
                }
                else if (SEMC1 < MAC1)
                {
                    return Trigger{4.1592, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1591, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.1589, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.17)
        {
            if (C3_C8_S_Cont_LB1 == -1 && C3_C5_S_Cont_LB1 == -1)
            {
                return Trigger{4.1792, 0, nullptr, nullptr, true};
            }
            else if (MAL2 > UB2C13)
            {
                return Trigger{4.1799, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 > MAC1 && SEMC2 > MAC2 && SEMC3 > MAC3)
            {
                if (C2_SEMTrend != -0.1 || C3_SEMTrend != -0.1)
                {
                    return Trigger{4.1798, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.1797, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC3 < MAC3)
            {
                return Trigger{4.1796, 0, nullptr, nullptr, true};
            }
            else if (SEMC2 < MAC2)
            {
                return Trigger{4.1795, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 < MAC1)
            {
                return Trigger{4.1794, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.1793, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.22)
        {
            if (SEMC13 > UBC13)
            {
                return Trigger{4.2299, 0, nullptr, nullptr, true};
            }
            else if (SEMC8 > UBC8)
            {
                return Trigger{4.2298, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 > UBC5)
            {
                return Trigger{4.2297, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.2296, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.95)
        {
            return Trigger{4.9599, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 4.46)
        {
            if (SEMC21 > MAC89)
            {
                if (MAL2 > SEMC21)
                {
                    return Trigger{4.4699, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4698, 0, nullptr, nullptr, true};
                }
            }
            else if (SEMC5 > SEMC21 && SEMC8 > SEMC21)
            {
                if (SEMC5 < MAC5 && SEMC1 > SEMC5)
                {
                    return Trigger{4.4697, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4696, 0, nullptr, nullptr, true};
                }
            }
            else if (MAL2 > MAC89)
            {
                if (SEMC1 > SEMC2)
                {
                    return Trigger{4.4695, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{4.4694, 0, nullptr, nullptr, true};
                }
            }
            else
            {
                return Trigger{4.4693, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 1.93)
        {
            if (C5_SEMShortTrend == -1)
            {
                return Trigger{1.9349, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC5 && C5_SEMTrend != -0.1 && SEMC2 > MAC2 && MAL2 > MAC2 && SEMC1 > MAC1 && MAL2 > MAC1 && MAC1 > SEMC5 && SEMC1 > SEMC5 && MAC1 > SEMC4 && SEMC1 > SEMC4 && MAC2 > SEMC5 && SEMC2 > SEMC5 && MAC2 > SEMC4 && SEMC2 > SEMC4)
            {
                return Trigger{1.9397, 0, nullptr, nullptr, true};
            }
            else if (MAL2 >= MAC5 && C5_SEMTrend != -0.1 && SEMC1 > MAC1 && MAL2 > MAC1 && MAC1 > SEMC5 && SEMC1 > SEMC5 && MAC1 > SEMC4 && SEMC1 > SEMC4)
            {
                return Trigger{1.9395, 0, nullptr, nullptr, true};
            }
            else if (MAL2 < MAC5 && SEMC1 > MAC1 && MAL2 > MAC1 && MAC1 > SEMC5 && SEMC1 > SEMC5 && MAC1 > SEMC4 && SEMC1 > SEMC4)
            {
                return Trigger{1.9319, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 < MAC1 && SEMC1 < SEMC5 && SEMC1 < MAC1 && SEMC4 < MAC1 && SEMC3 < MAC1 && SEMC2 < MAC1 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAC1 < MAC2 && MAC1 < MAC3 && MAC1 < MAC5 && SEMC2 < LBC2 && MAC2 < MAC3 && MAC2 < MAC5 && SEMC2 < SEMC5 && SEMC3 < LBC3 && MAC3 < MAC5 && SEMC3 < SEMC5 && SEMC4 < MAC4 && SEMC2 < SEMC4 && SEMC3 < SEMC4 && SEMC4 < SEMC5)
            {
                return Trigger{1.9394, 0, nullptr, nullptr, true};
            }
            else if (SEMC5 < MAC1 && SEMC4 < MAC1 && SEMC3 < MAC1 && SEMC2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAC1 < MAC2 && MAC1 < MAC3 && MAC1 < MAC5 && SEMC2 < LBC2 && MAC2 < MAC3 && MAC2 < MAC5 && SEMC2 < SEMC5 && SEMC3 < LBC3 && MAC3 < MAC5 && SEMC3 < SEMC5 && SEMC4 < MAC4 && SEMC4 < SEMC5 && SEMC5 < LBC5)
            {
                return Trigger{1.9393, 0, nullptr, nullptr, true};
            }
            else if (SEMC4 < MAC1 && SEMC3 < MAC1 && SEMC2 < MAC1 && MAL2 < MAC1 && MAL2 < MAC2 && MAL2 < MAC3 && MAL2 < MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && SEMC1 < SEMC5 && SEMC1 < MAC1 && MAC1 < MAC2 && MAC1 < MAC3 && MAC1 < MAC5 && SEMC2 < MAC2 && MAC2 < MAC3 && MAC2 < MAC5 && SEMC2 < SEMC5 && SEMC3 < MAC3 && MAC3 < MAC5 && SEMC3 < SEMC5 && SEMC4 < MAC4 && SEMC2 < SEMC4 && SEMC3 < SEMC4 && SEMC5 > SEMC4 && SEMC5 > MAC1)
            {
                return Trigger{1.9392, 0, nullptr, nullptr, true};
            }
            else if (SEMC1 < MAC1 && (MAL2 < SEMC2 || MAL2 < SEMC3 || MAL2 < SEMC4) && MAL2 < MAC1 && SEMC3 < MAC3)
            {
                if (SEMC1 < LB2C5)
                {
                    return Trigger{1.9348, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9318, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_SEMShortTrend == 0)
            {
                if (MAL2 < MAC5)
                {
                    return Trigger{1.9399, 0, nullptr, nullptr, true};
                }
                else
                {
                    return Trigger{1.9398, 0, nullptr, nullptr, true};
                }
            }
            else if (C5_SEMShortTrend == 1)
            {
                return Trigger{1.9396, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 4.38)
        {
            if (SEMC13 < LBC13 && SEMC21 < LBC21)
            {
                return Trigger{4.3899, 0, nullptr, nullptr, true};
            }
            else if (SEMC13 < LBC8)
            {
                return Trigger{4.3898, 0, nullptr, nullptr, true};
            }
            else
            {
                return Trigger{4.3849, 0, nullptr, nullptr, true};
            }
        }

        if (basicTrigger == 9.16)
        {
            return Trigger{9.1699, 0, nullptr, nullptr, true};
        }

        if (basicTrigger == 9.15)
        {
            return Trigger{9.1599, 0, nullptr, nullptr, true};
        }

        if ((basicTrigger == 3 || basicTrigger == 9))
        {
            if (C5_Pivot_Status == -2 && C21_Pivot_Status == -2 && MAC1 < MAC3)
            {
                return Trigger{1.88, 0, nullptr, nullptr, true};
            }
            else if (C21_Pivot_Status == -2 && MAC1 < MAC3)
            {
                return Trigger{1.87, 0, nullptr, nullptr, true};
            }
            else if (C3_C13_Flag_Trend_Lower == 1)
            {
                if (MAC1 > MAC3)
                {
                    if (C5_Pivot_Status == -2 && MAC1 > MAC3)
                    {
                        return Trigger{9.9999, 0, nullptr, nullptr, true};
                    }
                    else if (MAC2 < MAC3)
                    {
                        if (C21_MajorTrend == -1 || MAC5 < MAC89)
                        {
                            return Trigger{9.9899, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > SEMC2 && SEMC2 > SEMC3)
                        {
                            if (SEMC1 > SEMC5 && SEMC2 > SEMC5)
                            {
                                return Trigger{9.9898, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 > SEMC4 && SEMC2 > SEMC4 && SEMC5 > UBC5)
                            {
                                return Trigger{9.9897, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{9.9896, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC1 < MAC1 && SEMC2 > SEMC4 && SEMC2 > SEMC3 && SEMC2 > MAC2 && SEMC5 > UBC5)
                        {
                            return Trigger{9.9895, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{9.9819, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC1 < MAC2)
                    {
                        if (MAC1 < MAC2 && MAL2 > MAC5 && MAL1 > MAC5 && L1_C3_S_cont_MAC == 0 && SEMC2 < MAC2 && MAC2 > MAC3 && SEMC3 > MAC3 && SEMC5 > UBC5 && MAL2 > C5_MAC_SupRes)
                        {
                            return Trigger{9.9799, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < MAC2 && (MAL2 < MAC5 || MAL1 < MAC5) && MAC2 > MAC3)
                        {
                            return Trigger{9.9749, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{9.9719, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC2 > MAC3 && MAC1 > MAC2)
                    {
                        if (SEMC5 < MAC5)
                        {
                            if (C21_MajorTrend == -1 || MAC5 < MAC89)
                            {
                                if (MAL2 < MAC5 || MAC1 < MAC5)
                                {
                                    return Trigger{9.9699, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    if (MAL2 > MAL1)
                                    {
                                        return Trigger{9.9698, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9697, 0, nullptr, nullptr, true};
                                    }
                                }
                            }
                            else if (MAC3 < MAC5)
                            {
                                if (MAL2 < MAC5)
                                {
                                    if (MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && MAC4 < MAC5 && MAL2 < MAC1 && (MAL2 < MAC2 || MAL2 < MAC3 || MAL2 < MAC4 && SEMC1 < MAC2 && SEMC1 < MAC3 && SEMC1 < MAC4 && SEMC1 < LBC1 && SEMC2 > MAC2 && SEMC3 > MAC3) && SEMC2 > SEMC5 && SEMC3 > SEMC5 && MAL2 > MAC13 && MAL2 > MAC21)
                                    {
                                        return Trigger{9.9696, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC1 > LBC1 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && MAL2 < SEMC2)
                                    {
                                        return Trigger{9.9649, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC2 < MAC2 && SEMC3 < MAC3 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > SEMC3 && MAL2 < SEMC2 && MAL2 < SEMC3)
                                    {
                                        return Trigger{9.9648, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC1 > MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC4 > MAC4 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && SEMC2 < SEMC3 && SEMC2 < SEMC4)
                                    {
                                        return Trigger{9.9647, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAL2 < MAC13 || MAL2 < MAC21 && MAL1 < MAC5 && MAC1 < MAC5 && MAC2 < MAC5 && MAC3 < MAC5 && MAC4 < MAC5 && SEMC1 < MAC5 && SEMC5 < MAC5 && SEMC2 > MAC2 && MAL2 < SEMC2)
                                    {
                                        return Trigger{9.9646, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9619, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (MAL2 > MAC5)
                                {
                                    if (cParam.L2_L1_MA_Conf == 1 && MAL2 > MAC1 && MAL1 > MAC1)
                                    {
                                        return Trigger{9.9695, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC1 < MAC1 && MAL1 > MAC1 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1 && MAL2 < MAC1 && MAL2 > SEMC4 && MAC1 > MAC5 && SEMC2 > SEMC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5)
                                    {
                                        return Trigger{9.9694, 0, nullptr, nullptr, true};
                                    }
                                    else if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                                    {
                                        return Trigger{9.9645, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9618, 0, nullptr, nullptr, true};
                                    }
                                }
                                else
                                {
                                    return Trigger{9.9617, 0, nullptr, nullptr, true};
                                }
                            }
                            else
                            {
                                return Trigger{9.9601, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC3 < MAC3)
                        {
                            return Trigger{9.9599, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC2 < MAC2)
                        {
                            if (MAL2 > MAC2 && MAL2 < SEMC1 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < SEMC5 && SEMC1 > MAC1 && SEMC1 < SEMC5 && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4)
                            {
                                return Trigger{9.9449, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < MAC3 && MAL2 < C2_MAC_SupRes && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC5)
                            {
                                if (cClose > MAC2 || cHigh >= MAC2)
                                {
                                    return Trigger{9.9448, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{9.9447, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAC2 && SEMC1 < MAC1 && MAL2 > SEMC1 && MAL2 > C2_MAC_SupRes && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4 && SEMC3 < SEMC5 && SEMC3 > MAC3 && SEMC4 > MAC4 && SEMC5 > MAC5 && SEMC4 < SEMC5)
                            {
                                return Trigger{9.9499, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < MAC2 && SEMC1 < MAC1 && MAL2 > SEMC1 && MAL2 > MAC3 && MAL2 > LBC2 && C2_UBLB2_Dir == 1 && C3_UBLB1_Dir == -1 && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC2 < SEMC5 && SEMC3 < SEMC4 && SEMC3 < SEMC5 && SEMC4 > SEMC5)
                            {
                                return Trigger{9.9498, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{9.9419, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC1 < MAC1)
                        {
                            if (MAC3 < MAC5)
                            {
                                if (MAL2 > MAC5)
                                {
                                    if (cParam.L2_L1_MA_Conf == 1 && MAL2 > MAC1 && MAL1 > MAC1)
                                    {
                                        return Trigger{9.9399, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC1 < MAC1 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1 && MAL2 < MAC1 && MAL2 > SEMC4 && MAC1 > MAC5 && SEMC3 > SEMC4 && SEMC4 > SEMC5 && SEMC5 > MAC5)
                                    {
                                        return Trigger{9.9398, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAL2 > MAC5 && MAL1 > MAC5 && MAC1 > MAC5 && MAC2 > MAC5 && MAL2 < MAC1 && MAL2 > MAC2 && MAL2 > MAC3 && MAL2 > MAC4 && MAL1 < MAC1 && SEMC1 < MAC1 && SEMC1 > MAC2 && SEMC1 > MAC3 && SEMC1 > MAC4 && SEMC1 > MAC5 && SEMC2 > MAC2 && SEMC3 > MAC3 && SEMC2 > MAC5 && SEMC3 > MAC5 && SEMC4 > MAC5 && SEMC1 > SEMC5 && SEMC2 > SEMC5 && SEMC3 > SEMC5 && SEMC4 > SEMC5 && SEMC1 > SEMC4 && SEMC2 > SEMC4 && SEMC3 > SEMC4 && SEMC5 < UBC5 && SEMC4 < UBC4 && pC1_UBLB2_Dir == 1 && pL1_UBLB2_Dir == 1)
                                    {
                                        return Trigger{9.9397, 0, nullptr, nullptr, true};
                                    }
                                    else if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                                    {
                                        if (pC1_UBLB2_Dir == -1 || pL1_UBLB2_Dir == -1)
                                        {
                                            return Trigger{9.9349, 0, nullptr, nullptr, true};
                                        }
                                        else if (MAL2 < MAC2)
                                        {
                                            return Trigger{9.9348, 0, nullptr, nullptr, true};
                                        }
                                        else if (SEMC2 > SEMC3)
                                        {
                                            return Trigger{9.9347, 0, nullptr, nullptr, true};
                                        }
                                        else
                                        {
                                            return Trigger{9.9346, 0, nullptr, nullptr, true};
                                        }
                                    }
                                    else
                                    {
                                        return Trigger{9.9319, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (MAL2 <= MAC5)
                                {
                                    if ((cParam.L2_L1_MA_Conf == -1 || MAL2 < MAC1 || MAL1 < MAC1) && MAL2 < SEMC2)
                                    {
                                        return Trigger{9.9345, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9318, 0, nullptr, nullptr, true};
                                    }
                                }
                            }
                            else if (MAL2 < MAC5)
                            {
                                if (MAC1 > MAC5 && SEMC1 < LBC1 && MAL2 > SEMC1 && MAC2 > MAC5 && MAC3 > MAC4 && MAC3 > MAC5 && MAC4 > MAC5)
                                {
                                    return Trigger{9.9395, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{9.9317, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAC3)
                            {
                                if (SEMC5 < SEMC8 && SEMC4 < SEMC5 && SEMC3 < SEMC4 && SEMC2 < SEMC3 && SEMC1 < LBC1)
                                {
                                    return Trigger{9.9344, 0, nullptr, nullptr, true};
                                }
                                else if (MAL2 < MAC4 && MAL2 < MAC3 && (MAC1 > SEMC8 || MAC1 > SEMC13 || MAC1 > UBC13) && !(SEMC5 < SEMC8 && SEMC4 < SEMC5 && SEMC3 < SEMC4 && SEMC2 < SEMC3))
                                {
                                    return Trigger{9.9394, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC13 < SEMC21 && SEMC13 < UBC13 && C13_SEMTrend == -0.1 && SEMC1 < LBC1)
                                {
                                    return Trigger{9.9343, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC13 > SEMC21 && C1_SEMTrend != -0.1 && SEMC8 > SEMC13 && SEMC5 > SEMC13 && SEMC5 > SEMC13 && SEMC3 > SEMC13 && MAC3 > SEMC13)
                                {
                                    return Trigger{9.9393, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC8 > SEMC13 && MAC5 > UBC13 && SEMC8 > UBC13 && SEMC13 > UBC13 && SEMC5 < SEMC8 && SEMC5 > UBC5 && SEMC4 < SEMC8 && SEMC3 < SEMC8 && SEMC2 < SEMC8 && MAC1 < UBC5)
                                {
                                    return Trigger{9.9392, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{9.9316, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAC2)
                            {
                                if (C21_Pivot_Status == -2)
                                {
                                    if (MAC2 > UBC5 && MAC1 < UBC4 && MAC1 > UBC5 && SEMC2 > MAC1)
                                    {
                                        return Trigger{9.9335, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9313, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (((C5_C8_S_Cont_MAC == -1 && C3_C5_S_Cont_MAC == -1) || (C3_C5_S_Cont_MAC == -1)) && L2_MAC_Pivot_Trend == 1 && cClose < L2_MAC_SupRes && cClose < MAC2 && cClose < SEMC2 && MAC2 > UBC5 && MAC1 < UBC4 && MAC1 > UBC5 && SEMC2 > MAC1)
                                {
                                    return Trigger{9.9334, 0, nullptr, nullptr, true};
                                }
                                else if (C5_MAC_Pivot_Trend == -1 && C2_MAC_Pivot_Trend == 1)
                                {
                                    if (SEMC3 > SEMC5 && SEMC3 > SEMC4 && SEMC2 < UBC1 && SEMC2 < UBC2 && SEMC2 < UBC3 && MAL2 < UBC5 && MAC1 > UBC5)
                                    {
                                        return Trigger{9.9387, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9386, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (C5_MAC_Pivot_Trend == 1 && C2_MAC_Pivot_Trend == -1)
                                {
                                    return Trigger{9.9385, 0, nullptr, nullptr, true};
                                }
                                else if (C5_MAC_Pivot_Trend == 1 && C2_MAC_Pivot_Trend == 1)
                                {
                                    if (MAC2 > UBC5)
                                    {
                                        if ((SEMC2 > UBC1 || SEMC2 > UBC2) && SEMC2 > UBC4 && UBC2 > UBC4 && UBC1 > UBC4 && MAC1 > UBC4)
                                        {
                                            return Trigger{9.9342, 0, nullptr, nullptr, true};
                                        }
                                        else if (MAC1 > UBC4 && SEMC2 < UBC1 && SEMC2 < UBC2 && SEMC2 < UBC3 && MAL2 > UBC5)
                                        {
                                            return Trigger{9.9384, 0, nullptr, nullptr, true};
                                        }
                                        else if (MAC1 > UBC4 && SEMC2 < UBC1 && SEMC2 < UBC2 && MAL2 > UBC5)
                                        {
                                            return Trigger{9.9383, 0, nullptr, nullptr, true};
                                        }
                                        else if (MAC1 < UBC4 && MAL2 > UBC5 && MAC1 > UBC5 && SEMC2 > MAC1)
                                        {
                                            return Trigger{9.9341, 0, nullptr, nullptr, true};
                                        }
                                        else if (MAC1 < UBC4 && MAL2 < UBC5 && MAC1 > UBC5 && SEMC2 > MAC1)
                                        {
                                            return Trigger{9.9339, 0, nullptr, nullptr, true};
                                        }
                                        else if (UBC1 < UBC3 && UBC1 > UBC5 && UBC3 > UBC5)
                                        {
                                            return Trigger{9.9338, 0, nullptr, nullptr, true};
                                        }
                                        else
                                        {
                                            return Trigger{9.9315, 0, nullptr, nullptr, true};
                                        }
                                    }
                                    else if (SEMC2 > UBC1 || SEMC2 > UBC2 || SEMC2 > UBC3)
                                    {
                                        return Trigger{9.9337, 0, nullptr, nullptr, true};
                                    }
                                    else if (UBC1 < UBC2 && UBC2 < UBC3)
                                    {
                                        return Trigger{9.9336, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC1 > UBC5 && MAL2 < UBC5)
                                    {
                                        return Trigger{9.9382, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC2 > UBC9 && MAC1 > UBC4)
                                    {
                                        return Trigger{9.9381, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC2 > UBC7 && MAC2 > UBC8 && MAC2 > UBC9)
                                    {
                                        return Trigger{9.9379, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC1 > UBC4 && MAC1 > UBC5)
                                    {
                                        return Trigger{9.9375, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9314, 0, nullptr, nullptr, true};
                                    }
                                }
                                else
                                {
                                    return Trigger{9.9313, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAC1)
                            {
                                if (MAC1 > SEMC3 && MAC1 > SEMC4 && MAC1 > SEMC5)
                                {
                                    return Trigger{9.9299, 0, nullptr, nullptr, true};
                                }
                                else if (MAC1 > SEMC4 && MAC1 > SEMC5)
                                {
                                    return Trigger{9.9298, 0, nullptr, nullptr, true};
                                }
                                else if (MAC1 > SEMC5 && MAL2 > SEMC5)
                                {
                                    if (C1_C5_S_Cont_LB1 == -1 || C1_C5_Conf_SEMs == -1)
                                    {
                                        return Trigger{9.9297, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAL1 > UBC3)
                                    {
                                        return Trigger{9.9296, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{9.9295, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (MAC1 > SEMC5 && MAL2 <= SEMC5)
                                {
                                    return Trigger{9.9294, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{9.9218, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < MAL1)
                            {
                                return Trigger{9.9288, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{9.9219, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{9.9201, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{9.9119, 0, nullptr, nullptr, true};
                    }
                }
                else if (C5_Pivot_Status == -2 && MAC1 < MAC3)
                {
                    return Trigger{9.8999, 0, nullptr, nullptr, true};
                }
                else if (C5_Pivot_Status_Odd > 0 && MAC1 < MAC3)
                {
                    if (MAC3 < MAC5 && MAC4 < MAC5 && SEMC4 < MAC1)
                    {
                        return Trigger{9.7999, 0, nullptr, nullptr, true};
                    }
                    else if (MAC3 > MAC5 && MAC4 > MAC5 && MAL2 > MAC5 && MAL2 > LBC2)
                    {
                        return Trigger{9.7998, 0, nullptr, nullptr, true};
                    }
                    else if (MAC3 < MAC5 && SEMC4 > MAC1 && MAL2 < MAC5 && SEMC2 < MAC2 && MAL2 < LBC2 && MAL2 < SEMC4 && MAL2 < SEMC3)
                    {
                        return Trigger{9.7949, 0, nullptr, nullptr, true};
                    }
                    else if (MAC3 > MAC5 && MAC2 < MAC3 && SEMC3 < MAC3 && MAL2 > MAC5 && SEMC2 < MAC2 && MAL2 < LBC2 && MAL2 < SEMC2 && MAL2 < MAC1)
                    {
                        return Trigger{9.7948, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.7919, 0, nullptr, nullptr, true};
                    }
                }
                else if (C2_MAC_Pivot_Trend == -1 && C5_MAC_Pivot_Trend == 1)
                {
                    return Trigger{9.8899, 0, nullptr, nullptr, true};
                }
                else if (MAC1 < MAC3 && MAC2 > MAC3)
                {
                    if (MAC1 < MAC5)
                    {
                        return Trigger{9.8799, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.8798, 0, nullptr, nullptr, true};
                    }
                }
                else if (C21_Pivot_Status == -2)
                {
                    return Trigger{9.8699, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 > MAC5 && (MAL2 < LBC5 || (SEML2 < LBC5 && MAL2 < LBC4)))
                {
                    return Trigger{9.8199, 0, nullptr, nullptr, true};
                }
                else if (SEMC5 < MAC5)
                {
                    if (SEMC5 < MAC1 || SEMC5 < LBC5)
                    {
                        return Trigger{9.8599, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.8519, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC4 < MAC4)
                {
                    if (MAL2 > MAC4 || SEMC1 > MAC4)
                    {
                        return Trigger{9.8491, 0, nullptr, nullptr, true};
                    }
                    else if (C21_MajorTrend == -1 || MAC5 < MAC89)
                    {
                        if (SEMC4 < MAC5 && SEMC4 < MAC2 && SEMC3 < LBC3 && MAL2 > SEMC3)
                        {
                            return Trigger{9.8499, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC1 > SEMC2 && SEMC2 > SEMC3 && SEMC3 < LBC3 && MAL2 > SEMC3)
                        {
                            return Trigger{9.8498, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC4 < MAC5 && (SEMC1 > SEMC4 || SEML1 > SEMC4) && SEMC3 < LBC3 && MAL2 > SEMC3)
                        {
                            return Trigger{9.8497, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{9.8496, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC4 < MAC5 && SEMC4 < MAC2 && SEMC3 < LBC3 && MAL2 > SEMC3)
                    {
                        return Trigger{9.8495, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC1 > SEMC2 && SEMC2 > SEMC3 && SEMC3 < LBC3 && MAL2 > SEMC3)
                    {
                        return Trigger{9.8494, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC4 < MAC5 && (SEMC1 > SEMC4 || SEML1 > SEMC4) && SEMC3 < LBC3 && MAL2 > SEMC3)
                    {
                        return Trigger{9.8493, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 > MAC1 && SEMC1 > MAC1 && SEMC3 < LBC3 && MAL2 > SEMC3)
                    {
                        return Trigger{9.8492, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.8419, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC3 < MAC3)
                {
                    if (C21_MajorTrend == -1 || MAC5 < MAC89)
                    {
                        return Trigger{9.8399, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.8319, 0, nullptr, nullptr, true};
                    }
                }
                else if (SEMC2 < MAC2)
                {
                    if ((SEMC2 < MAL2 && SEMC2 < LBC2) && C3_UBLB1_Dir == 1)
                    {
                        return Trigger{9.8299, 0, nullptr, nullptr, true};
                    }
                    else if (SEMC2 > MAL2 && (SEMC2 > LBC2 || C3_UBLB1_Dir == -1))
                    {
                        return Trigger{9.8249, 0, nullptr, nullptr, true};
                    }
                    else
                    {
                        return Trigger{9.8219, 0, nullptr, nullptr, true};
                    }
                }
                else
                {
                    return Trigger{9.41, 0, nullptr, nullptr, true};
                }
            }
            else if (C3_C13_Flag_Trend_Lower == -1 && C5_C21_Flag_Trend_Lower == 1)
            {
                return Trigger{9.79, 0, nullptr, nullptr, true};
            }
            else if (C3_C13_Flag_Trend_Lower == -1 && C5_C21_Flag_Trend_Lower == -1)
            {
                return Trigger{9.29, 0, nullptr, nullptr, true};
            }
        }

        if ((basicTrigger == 8 || basicTrigger == 2))
        {
            if (C5_C21_Flag_Trend_Lower == 1)
            {
                if (C3_C13_Flag_Trend_Lower == 1)
                {
                    if (MAL2 < LB2C5 && MAC3 > MAC13)
                    {
                        return Trigger{8.8989, 0, nullptr, nullptr, true};
                    }
                    else if (C5_Pivot_Status_Odd > 0 && MAC1 < MAC3)
                    {
                        return Trigger{8.8991, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 < LB2C13)
                    {
                        return Trigger{8.8999, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 < LBC13)
                    {
                        return Trigger{8.8998, 0, nullptr, nullptr, true};
                    }
                    else if (MAL2 < MAC13)
                    {
                        if (MAC3 < MAC13)
                        {
                            return Trigger{8.8997, 0, nullptr, nullptr, true};
                        }
                        else if (MAC2 < MAC13)
                        {
                            return Trigger{8.8996, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 < MAC13)
                        {
                            return Trigger{8.8995, 0, nullptr, nullptr, true};
                        }
                        else if (MAL2 < MAC13)
                        {
                            return Trigger{8.8994, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.8993, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 >= MAC13)
                    {
                        return Trigger{8.8992, 0, nullptr, nullptr, true};
                    }
                }
                else if (C3_C13_Flag_Trend_Lower == -1)
                {
                    if (MAC1 < LB2C13)
                    {
                        if (MAC2 < LB2C13 && SEMC8 < MAC2)
                        {
                            return Trigger{8.6999, 0, nullptr, nullptr, true};
                        }
                        else if (LB2C13 > LBC21)
                        {
                            if (C21_UBLB1_Dir == -1)
                            {
                                if (SEMC4 < MAC1 && MAL2 > MAC1 && MAL2 > MAL1 && (MAL1 > MAC1 || SEMC1 > MAC1) && MAC1 < LBC5 && MAC1 < LBC4 && MAC1 < MAC2)
                                {
                                    return Trigger{8.6998, 0, nullptr, nullptr, true};
                                }
                                else if (MAC2 < LBC5 && MAL2 > MAC1 && MAL2 > MAL1 && (MAL1 > MAC1 || SEMC1 > MAC1))
                                {
                                    return Trigger{8.6997, 0, nullptr, nullptr, true};
                                }
                                else if (MAL2 < LBC2 && (MAL2 < SEMC5 || MAL2 < SEMC4 || MAL2 < SEMC3 || MAL2 < SEMC2))
                                {
                                    return Trigger{8.6949, 0, nullptr, nullptr, true};
                                }
                                else if ((MAL2 < SEMC5 || MAL2 < SEMC4) && ((SEMC5 > MAC1 && MAC2 < LBC5) || SEMC4 > MAC1))
                                {
                                    return Trigger{8.6948, 0, nullptr, nullptr, true};
                                }
                                else if (MAC2 < LBC5 && MAL2 < LB2C13 && MAL2 < LBC5 && (MAL2 < MAC1 || MAL1 < MAC1 || MAL2 < MAL1))
                                {
                                    return Trigger{8.6947, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.69, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (C21_UBLB1_Dir == 1)
                            {
                                if (MAL2 > LBC21)
                                {
                                    if (SEMC4 < MAC1 && MAC1 < MAC2 && SEMC3 < MAC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4 && SEMC5 < LBC4 && (MAC1 < LBC4 || (SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4)))
                                    {
                                        return Trigger{8.6996, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC4 > MAC1 && MAL2 < LBC2)
                                    {
                                        return Trigger{8.6946, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{8.69, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (MAL2 < LBC21 && C21_UBLB2_Dir == -1)
                                {
                                    if (SEMC4 < MAC1 && MAL2 > LBC2)
                                    {
                                        return Trigger{8.6995, 0, nullptr, nullptr, true};
                                    }
                                    else if (SEMC4 > MAC1 && MAL2 < LBC2)
                                    {
                                        return Trigger{8.6945, 0, nullptr, nullptr, true};
                                    }
                                    else if (MAC2 < LBC5 && SEMC5 > MAC1 && MAL2 < LBC2)
                                    {
                                        return Trigger{8.6944, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{8.69, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (MAL2 < LBC21 && C21_UBLB2_Dir == 1)
                                {
                                    if (MAL2 < LBC2 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < SEMC5)
                                    {
                                        return Trigger{8.6943, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{8.69, 0, nullptr, nullptr, true};
                                    }
                                }
                            }
                        }
                        else if (LB2C13 <= LBC21 && LB2C13 > LB2C21)
                        {
                            if (MAL2 < LBC21 && C21_UBLB2_Dir == -1)
                            {
                                if (MAC2 < LBC5 && MAL2 < LBC2 && SEMC3 < SEMC5)
                                {
                                    return Trigger{8.6942, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.69, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < LBC21 && MAL2 > LB2C21 && C21_UBLB2_Dir == 1)
                            {
                                if (MAC2 < LBC5 && MAL2 < LBC2 && SEMC5 < LBC2 && SEMC2 < LBC2 && MAL2 < SEMC2 && MAL2 < SEMC5)
                                {
                                    return Trigger{8.6941, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.69, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 < LB2C21)
                            {
                                if (MAL2 < LBC2 && LBC2 < LB2C21 && MAC2 < LBC5 && SEMC5 < LB2C21 && MAL2 < SEMC5)
                                {
                                    return Trigger{8.6939, 0, nullptr, nullptr, true};
                                }
                                else if (MAL2 < LBC2 && LBC2 < LB2C21 && MAC2 > LBC5 && SEMC4 < LB2C21 && MAL2 < SEMC4 && MAL2 < SEMC3)
                                {
                                    return Trigger{8.6938, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.69, 0, nullptr, nullptr, true};
                                }
                            }
                            else
                            {
                                return Trigger{8.69, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (LB2C13 < LB2C21)
                        {
                            return Trigger{8.69, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.69, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < LB2C13)
                    {
                        if (C21_UBLB1_Dir == -1)
                        {
                            if (MAC2 > LBC5 && SEMC4 < MAC1 && MAC1 < MAC2 && SEMC3 < MAC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4 && SEMC5 < LBC4 && (MAC1 < LBC4 || (SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4)) && LB2C13 < MAC21)
                            {
                                return Trigger{8.6899, 0, nullptr, nullptr, true};
                            }
                            else if (((MAC1 > LBC5 && SEMC2 > LBC4) || MAC1 > MAC2) && SEMC5 < MAC1 && SEMC4 < MAC1 && SEMC5 < LBC2 && SEMC4 < LBC2)
                            {
                                return Trigger{8.6849, 0, nullptr, nullptr, true};
                            }
                            else if (LBC5 > LB2C13 && LB2C13 > MAC21 && SEMC4 < MAC1 && SEMC3 > SEMC4 && MAL2 < LBC2)
                            {
                                return Trigger{8.6848, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < LBC2 && MAC2 < LBC5 && SEMC5 > MAC1 && MAL2 < SEMC5 && SEMC4 < SEMC5 && SEMC3 < SEMC5 && SEMC2 < SEMC4 && SEMC1 < SEMC5 && SEMC4 < LBC2)
                            {
                                return Trigger{8.6847, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.68, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (C21_UBLB1_Dir == 1)
                        {
                            if (MAL2 <= LBC21)
                            {
                                if (SEMC4 < MAC1 && MAC1 < MAC2 && SEMC3 < MAC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4 && SEMC5 < LBC4 && (MAC1 < LBC4 || (SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4)))
                                {
                                    return Trigger{8.6898, 0, nullptr, nullptr, true};
                                }
                                else if (((MAC1 > LBC5 && SEMC2 > LBC4) || MAC1 > MAC2) && SEMC5 < MAC1 && SEMC4 < MAC1 && SEMC5 < LBC2 && SEMC4 < LBC2)
                                {
                                    return Trigger{8.6846, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC4 > MAC1 && MAL2 < LBC2 && MAC1 < LBC4)
                                {
                                    return Trigger{8.6845, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.68, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAL2 > LBC21)
                            {
                                if (SEMC4 < MAC1 && MAC1 < MAC2 && SEMC3 < MAC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4 && SEMC5 < LBC4 && (MAC1 < LBC4 || (SEMC2 < LBC4 && SEMC3 < LBC4 && SEMC4 < LBC4)))
                                {
                                    return Trigger{8.6897, 0, nullptr, nullptr, true};
                                }
                                else if (((MAC1 > LBC5 && SEMC2 > LBC4) || MAC1 > MAC2) && SEMC5 < MAC1 && SEMC4 < MAC1 && SEMC5 < LBC2 && SEMC4 < LBC2)
                                {
                                    return Trigger{8.6844, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC4 > MAC1 && MAL2 < LBC2 && MAC1 < LBC4)
                                {
                                    return Trigger{8.6843, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.68, 0, nullptr, nullptr, true};
                                }
                            }
                        }
                        else if (MAL2 < LB2C21)
                        {
                            return Trigger{8.68, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.68, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < LBC13 && MAL2 > LB2C13)
                    {
                        if (MAC1 < LBC13)
                        {
                            return Trigger{8.6799, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.67, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{8.63, 0, nullptr, nullptr, true};
                    }
                }
            }
            else if (C5_C21_Flag_Trend_Lower == -1)
            {
                if (C3_C13_Flag_Trend_Lower == 1)
                {
                    return Trigger{8.1198, 0, nullptr, nullptr, true};
                }
                else if (C3_C13_Flag_Trend_Lower == -1)
                {
                    if (C2_Pivot_Status_Odd > 0 && MAC2 < MAC5)
                    {
                        return Trigger{8.2998, 0, nullptr, nullptr, true};
                    }
                    else if (MAC2 < LB2C21)
                    {
                        if (C1_C5_LLB2_Cont_UB1 == 1 && SEMC1 < SEMC5 && SEMC2 < SEMC5 && SEMC3 < SEMC5 && SEMC4 < SEMC5 && SEMC2 < SEMC3 && MAL2 < MAC1 && MAL1 < MAC1 && SEMC2 < LBC2)
                        {
                            return Trigger{8.9999, 0, nullptr, nullptr, true};
                        }
                        else if (MAC3 < LB2C21 && (MAL2 > SEMC1 || MAL2 > SEMC2) && C3_C5_L_Cont_UB1 == 1 && SEMC13 < LB2C21 && LB2C13 < LB2C21)
                        {
                            return Trigger{8.9998, 0, nullptr, nullptr, true};
                        }
                        else if (MAC3 < LB2C21 && (MAL2 > MAC3 || MAL1 > MAC3 || MAC1 > MAC3 || MAC2 > MAC3))
                        {
                            return Trigger{8.9997, 0, nullptr, nullptr, true};
                        }
                        else if (MAC2 < LBC5 && LBC5 < LB2C21)
                        {
                            if (C2_Pivot_Status_Long == 0 && SEMC2 < LBC2 && SEMC1 < MAC1 && MAL2 < MAC1 && MAL2 > SEMC1 && MAL2 > SEMC2 && MAC3 > LB2C21 && LB2C13 < LB2C21 && SEMC13 > LB2C21 && SEMC5 < LB2C21)
                            {
                                return Trigger{8.9996, 0, nullptr, nullptr, true};
                            }
                            else if (MAC1 > MAC2 && SEMC2 > MAC2 && (SEMC2 < UBC2 || SEMC1 < MAC1 || MAL2 > MAC3) && MAL2 > MAC2 && C2_SEMTrend != -1)
                            {
                                return Trigger{8.9995, 0, nullptr, nullptr, true};
                            }
                            else if (C2_Pivot_Status_Long > 0)
                            {
                                if (C5_Pivot_Status_Long > 0)
                                {
                                    return Trigger{8.9994, 0, nullptr, nullptr, true};
                                }
                                else if (MAC3 < LB2C21 && (SEMC2 < LBC2 || SEMC2 < MAC2) && MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 < MAC2 && MAL1 < LB2C13)
                                {
                                    return Trigger{8.9993, 0, nullptr, nullptr, true};
                                }
                                else if (MAL1 > MAC1 && MAL2 > MAC1)
                                {
                                    return Trigger{8.9992, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.9991, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAC3 < LB2C21)
                            {
                                return Trigger{8.9989, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9988, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{8.99, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (C2_Pivot_Status_Long == 2 && C2_MAC_SupRes > C5_MAC_SupRes)
                    {
                        if (C5_Pivot_Status_Long > 0)
                        {
                            if (C5_UBLB1_Dir == 1 && (MAL2 > SEMC2 || MAL2 > SEMC3 || MAL2 > SEMC4 || MAL2 > SEMC5))
                            {
                                return Trigger{8.9899, 0, nullptr, nullptr, true};
                            }
                            else if (C5_UBLB1_Dir == -1 && MAL2 < SEMC2 && MAL2 > MAC1 && MAL2 > MAC2 && MAL2 > MAC5 && SEMC2 > MAC2 && SEMC1 > MAC1)
                            {
                                return Trigger{8.9849, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.98, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (C5_Pivot_Status_Long == 0)
                        {
                            if (MAL2 > LBC2 && MAL2 < MAC2 && SEMC1 < MAC1 && MAL2 < MAC1 && MAL2 > SEMC1)
                            {
                                return Trigger{8.9898, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < LBC2 && MAC1 < LBC5 && MAL2 < SEMC13 && MAC2 < MAC3 && MAC3 < MAC5 && SEMC1 < MAC1 && SEMC2 < MAC2)
                            {
                                return Trigger{8.9848, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < LBC2 && MAC1 > LBC5 && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < SEMC5)
                            {
                                return Trigger{8.9847, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 > MAC2 && MAL2 > MAC1 && SEMC1 > MAC1 && MAL2 < SEMC1 && UBC2 < MAC5 && MAC3 < MAC5)
                            {
                                return Trigger{8.9846, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 > MAC1 && SEMC1 > MAC1 && MAL2 < SEMC1 && MAC1 < LBC5 && UB2C1 < MAC2 && MAC2 < MAC3)
                            {
                                return Trigger{8.9845, 0, nullptr, nullptr, true};
                            }
                            else if (C5_Pivot_Status_Long == 0)
                            {
                                return Trigger{8.98, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                    else if (MAC1 < LB2C21 && !(MAC3 < MAC5 && MAC3 < LBC13))
                    {
                        return Trigger{8.9799, 0, nullptr, nullptr, true};
                    }
                    else if (MAC2 < MAC5 && MAC2 < LBC13)
                    {
                        return Trigger{8.9699, 0, nullptr, nullptr, true};
                    }
                    else if (MAC2 > MAC5)
                    {
                        if (C2_C5_Conf_MAs == -1)
                        {
                            if (MAL2 > SEMC1 && MAL2 < MAC1 && MAC2 > MAC3)
                            {
                                return Trigger{8.9599, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 < SEMC1 && MAL2 > MAC1 && SEMC3 < SEMC5 && SEMC3 < MAC3 && SEMC5 < MAC5 && MAL2 < SEMC3 && MAL2 < SEMC5)
                            {
                                return Trigger{8.9549, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9519, 0, nullptr, nullptr, true};
                            }
                        }
                        else if ((C1_C2_S_Cont_MAC == -1 || C1_C3_S_Cont_MAC == -1) && MAL2 < SEMC2 && MAL2 < SEMC1 && SEML1 < SEMC2 && SEMC1 < SEMC2 && C2_UBLB2_Dir == -1 && C1_UBLB2_Dir == -1 && SEMC2 > UBC2 && (MAC2 < C2_MAC_SupRes || MAL2 < MAC21))
                        {
                            return Trigger{8.9548, 0, nullptr, nullptr, true};
                        }
                        else if ((L1_C1_S_Cont_LB1 == -1 || (L1_C2_S_Cont_LB1 == -1 && L1_UBLB1_Dir == -1)) && MAL2 < SEMC1 && C2_UBLB2_Dir == -1 && C1_UBLB2_Dir == -1 && SEMC2 > UBC2 && (MAC2 < C2_MAC_SupRes || MAL2 < MAC21))
                        {
                            return Trigger{8.9547, 0, nullptr, nullptr, true};
                        }
                        else if ((C2_C3_S_Cont_MAC == -1 || C2_C4_S_Cont_MAC == -1) && C2_UBLB2_Dir == -1 && SEMC2 > UBC2 && (MAC2 < C2_MAC_SupRes || MAL2 < MAC21))
                        {
                            return Trigger{8.9546, 0, nullptr, nullptr, true};
                        }
                        else if (cParam.SupRes_touch == 1 && C2_Pivot_Status_Long > 0 && MAC3 > MAC5)
                        {
                            if (SEMC5 < UBC5)
                            {
                                return Trigger{8.9598, 0, nullptr, nullptr, true};
                            }
                            else if (SEML2 > MAL2 && SEMC2 < SEMC3 && MAL2 > MAC1 && SEMC1 > MAC1)
                            {
                                return Trigger{8.9545, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9518, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC3 < MAC3)
                        {
                            if (MAL2 > SEMC2 && MAL2 < MAC3 && MAL2 > LBC5 && MAL2 > MAC1)
                            {
                                return Trigger{8.9597, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 > SEMC2 && MAL2 > LBC2 && MAL2 < MAC3 && MAL2 > LBC5 && MAL2 > SEMC1 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC2)
                            {
                                return Trigger{8.95969, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 > SEMC2 && MAL2 < LBC2 && MAL2 < MAC3 && MAL2 > LBC5 && MAL2 > SEMC1 && SEMC1 > SEMC2 && SEMC2 < SEMC3 && SEMC2 < MAC2 && SEMC1 < MAC1 && SEMC2 < LBC2 && SEMC5 > MAC5 && SEMC3 < MAC5)
                            {
                                return Trigger{8.95968, 0, nullptr, nullptr, true};
                            }
                            else if (MAC1 < MAC2 && SEMC2 < LBC2 && MAL2 < LBC2 && MAL2 < MAC3 && SEMC1 < SEMC2 && SEMC2 < SEMC3 && SEMC2 < MAC2 && SEMC1 < MAC1)
                            {
                                return Trigger{8.9544, 0, nullptr, nullptr, true};
                            }
                            else if (MAC1 > MAC2 && SEMC2 > UBC2 && SEMC1 < SEMC2 && MAL2 > MAC3 && SEML2 < MAC3)
                            {
                                return Trigger{8.9543, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9517, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAC1 < MAC2)
                        {
                            if (SEMC2 < LBC2 && SEMC2 < MAC1 && SEMC3 > MAC3 && SEMC3 > MAC2 && MAL2 < LBC2)
                            {
                                return Trigger{8.9595, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC2 < MAC2 && SEMC2 < MAC1 && SEMC2 > LBC2 && MAL2 > SEMC2 && SEMC3 > MAC3)
                            {
                                return Trigger{8.9594, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC2 < MAC2 && SEMC2 > LBC2 && MAL2 > SEMC2 && MAL1 > SEMC2 && SEMC3 > MAC3 && MAL2 > MAC1 && MAL1 > MAC1)
                            {
                                return Trigger{8.9593, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC2 < LBC2 && SEMC3 < MAC3 && MAL2 < LBC2 && MAL2 < SEMC2)
                            {
                                return Trigger{8.9542, 0, nullptr, nullptr, true};
                            }
                            else if ((SEMC2 > LBC2 || SEMC2 > MAC1) && SEMC3 > MAC3 && (MAL2 < SEMC2 || MAL1 < SEMC2))
                            {
                                return Trigger{8.9541, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9516, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < MAC3)
                        {
                            if (SEMC1 < MAC1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAC2 > MAC3 && MAC1 > MAC3 && MAL2 > SEMC1 && SEMC1 < LBC1 && C5_SEMTrend != -0.1 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && SEMC2 < SEMC3 && SEMC5 > MAC5)
                            {
                                return Trigger{8.9592, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC2 < MAC2 && (SEMC2 > LBC2 || SEMC2 > MAC1) && SEMC3 > MAC3 && MAL2 < SEMC2 && C5_SEMTrend == -0.1 && SEMC3 < SEMC5 && SEMC2 < SEMC5 && SEMC2 < SEMC3 && SEMC5 > UBC5)
                            {
                                return Trigger{8.9539, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9515, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < MAC2)
                        {
                            if (SEMC1 < MAC1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAC2 > MAC3 && MAC1 > MAC3 && MAL2 > SEMC1 && SEMC1 < LBC1 && SEMC5 > MAC5 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && SEMC2 < SEMC3 && SEMC2 < SEMC4 && SEMC3 > SEMC4)
                            {
                                return Trigger{8.9591, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < MAC1 && SEMC1 > LBC1 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 < SEMC2 && (SEMC2 < SEMC3 || (C5_SEMTrend == -0.1 && SEMC5 < UBC5 && SEMC1 < SEMC3)) && MAL2 < SEMC3)
                            {
                                return Trigger{8.9538, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < MAC1 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 < SEMC2 && MAL2 < SEMC3 && SEMC2 > SEMC4)
                            {
                                return Trigger{8.9537, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9514, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < MAC1)
                        {
                            if (SEMC5 < MAC5)
                            {
                                if (cParam.C1_SEM_LB1 == 1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAC2 > MAC3 && MAC1 > MAC3 && MAL2 > SEMC1 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && SEMC2 > SEMC4 && SEMC3 > SEMC4 && C1_C5_Conf_SEMs == 1)
                                {
                                    return Trigger{8.9589, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC1 < MAC1 && SEMC1 > LBC1 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 < SEMC2 && MAL2 < SEMC3 && cParam.C1_SEM_LB1 == 0)
                                {
                                    return Trigger{8.9536, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.9513, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (SEMC1 < LBC1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAC2 > MAC3 && MAC1 > MAC3 && MAL2 > SEMC1 && SEMC5 > MAC5 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && SEMC3 > SEMC4 && SEMC2 > SEMC4 && C1_C5_Conf_SEMs == 1)
                            {
                                return Trigger{8.9588, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < MAC1 && SEMC1 > LBC1 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 < SEMC2 && MAL2 < SEMC3 && cParam.C1_SEM_LB1 == 0 && (SEMC5 < MAC5 || SEMC2 < SEMC3 || (C5_SEMTrend == -0.1 && SEMC5 < UBC5 && SEMC1 < SEMC3) || SEMC3 < SEMC5 || MAC2 < MAC3 || (SEMC4 < SEMC5 && SEMC4 > MAC5 && SEMC5 > MAC5)))
                            {
                                return Trigger{8.9535, 0, nullptr, nullptr, true};
                            }
                            else if (C1_C5_Conf_SEMs == -1 && SEMC1 < SEMC5 && SEMC1 < LBC1 && SEMC3 > MAC3 && SEMC2 > MAC2 && MAL2 < SEMC2 && MAL2 < SEMC3 && MAL2 < SEMC4 && MAL2 < SEMC5 && (SEMC2 > SEMC3 || SEMC2 > SEMC4))
                            {
                                return Trigger{8.9534, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC1 < MAC1 && SEMC2 > MAC2 && SEMC3 > MAC3 && MAC2 > MAC3 && MAC1 > MAC3 && MAL2 > SEML1 && SEMC5 > MAC5 && SEMC3 > SEMC5 && SEMC2 > SEMC5 && SEMC1 > SEMC4 && SEMC3 > SEMC4 && SEMC2 > SEMC4 && SEMC2 > SEMC3 && C1_C5_Conf_SEMs == 1)
                            {
                                return Trigger{8.9587, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9512, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 < MAL1)
                        {
                            if ((MAC3 > MAC5 && SEMC5 > MAC5) || MAC1 > UBC5)
                            {
                                if (MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC4 && MAL2 > SEMC5)
                                {
                                    return Trigger{8.9586, 0, nullptr, nullptr, true};
                                }
                                else if (MAC1 > UBC5 && MAL1 > MAC1 && MAC1 > MAC2 && MAC2 > MAC3 && SEMC3 > SEMC4 && SEMC4 > SEMC5)
                                {
                                    return Trigger{8.9585, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.9511, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (MAC1 < UBC5 && (MAC3 < MAC5 || SEMC5 < MAC5) && MAL2 < SEMC1 && MAL2 < SEMC2 && MAL2 < SEMC3 && SEMC1 < SEMC2)
                            {
                                return Trigger{8.9533, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9509, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (MAL2 > MAL1)
                        {
                            if (MAC3 > MAC5 && SEMC5 > MAC5)
                            {
                                return Trigger{8.9584, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC5 > MAC5 && MAL2 > SEMC2 && MAL2 > SEMC3 && MAL2 > SEMC4 && MAL2 > SEMC5)
                            {
                                return Trigger{8.9583, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.9508, 0, nullptr, nullptr, true};
                            }
                        }
                        else
                        {
                            return Trigger{8.95, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAC5 < LBC21)
                    {
                        return Trigger{8.9399, 0, nullptr, nullptr, true};
                    }
                    else if (MAC2 < LBC13)
                    {
                        return Trigger{8.9299, 0, nullptr, nullptr, true};
                    }
                    else if (MAC1 < LBC13)
                    {
                        return Trigger{8.9199, 0, nullptr, nullptr, true};
                    }
                    else if (MAC5 < LBC13)
                    {
                        if (SEMC5 <= SEMC13)
                        {
                            if (MAL2 > MAC1 && SEML2 > MAC1)
                            {
                                if (L2_MAC_Pivot_Trend == 1)
                                {
                                    return Trigger{8.2989, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.298, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (C2_Pivot_Status_Long > 0 || MAC3 < C2_MAC_SupRes)
                            {
                                if (MAL2 < LB2C13)
                                {
                                    if (L2_MAC_Pivot_Trend == 1)
                                    {
                                        return Trigger{8.2979, 0, nullptr, nullptr, true};
                                    }
                                    else
                                    {
                                        return Trigger{8.297, 0, nullptr, nullptr, true};
                                    }
                                }
                                else if (SEMC1 < SEMC5)
                                {
                                    return Trigger{8.296, 0, nullptr, nullptr, true};
                                }
                                else if (SEMC1 < SEMC2 && SEMC2 < MAC2)
                                {
                                    return Trigger{8.295, 0, nullptr, nullptr, true};
                                }
                                else
                                {
                                    return Trigger{8.294, 0, nullptr, nullptr, true};
                                }
                            }
                            else if (SEMC5 < LB2C13 && LB2C13 < LB2C21)
                            {
                                return Trigger{8.2939, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.293, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC5 > SEMC13)
                        {
                            if (MAL2 > MAC5 && (SEMC1 > MAC1 && SEML2 > MAL2))
                            {
                                return Trigger{8.292, 0, nullptr, nullptr, true};
                            }
                            else if (MAL2 > MAC5 && (SEMC1 < MAC1 && SEML2 < MAL2))
                            {
                                return Trigger{8.2919, 0, nullptr, nullptr, true};
                            }
                            else if (SEMC3 < SEMC5)
                            {
                                return Trigger{8.291, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.289, 0, nullptr, nullptr, true};
                            }
                        }
                    }
                    else if (MAC1 < LB2C13 && cParam.C1_LB2C13_confirm == -1)
                    {
                        if (MAL2 > LB2C13)
                        {
                            if (SEML2 < MAL2)
                            {
                                return Trigger{8.2879, 0, nullptr, nullptr, true};
                            }
                            else
                            {
                                return Trigger{8.2878, 0, nullptr, nullptr, true};
                            }
                        }
                        else if (SEMC3 < SEMC5)
                        {
                            return Trigger{8.2877, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.287, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < LB2C13)
                    {
                        if (SEMC1 > LBC1 || SEMC1 > SEMC5 || SEML2 < MAL2)
                        {
                            return Trigger{8.286, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.285, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (C5_C13_L_Cont_UB2 == 1)
                    {
                        if (SEMC5 < LB2C13 && LB2C13 < LB2C21)
                        {
                            return Trigger{8.2849, 0, nullptr, nullptr, true};
                        }
                        else if (MAC1 > MAC5)
                        {
                            return Trigger{8.2848, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.284, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 < LB2C13 && LB2C13 < LB2C21)
                    {
                        if (SEMC3 > SEMC5)
                        {
                            return Trigger{8.283, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.282, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC5 < LB2C13 && MAL2 > MAC55)
                    {
                        if (SEMC3 > SEMC5)
                        {
                            return Trigger{8.275, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.274, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC3 < LB2C13 && LB2C13 < LB2C21)
                    {
                        if ((MAL2 > SEMC1 && MAL2 > SEMC2 && MAL2 > SEMC3) || (SEMC1 < MAC1 && SEMC2 < MAC2 && SEMC3 < MAC3))
                        {
                            return Trigger{8.281, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.279, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (SEMC3 > SEMC5 && (MAL2 > MAC1 || SEMC1 > MAC1))
                    {
                        if (C2_C8_L_Cont_UB2 == 1 || C3_C8_L_Cont_UB2 == 1 || C3_C5_L_Cont_UB1 == 1)
                        {
                            return Trigger{8.2789, 0, nullptr, nullptr, true};
                        }
                        else if (SEMC3 > MAC3 && SEMC5 > MAC5)
                        {
                            return Trigger{8.2788, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.278, 0, nullptr, nullptr, true};
                        }
                    }
                    else if (MAL2 < SEMC13 && MAL2 < SEMC21 && SEMC13 < SEMC21 && MAC5 < MAC13 && ((MAL2 < MAC1 && MAL2 < MAC1) || C2_UBLB1_Dir == -1))
                    {
                        return Trigger{8.277, 0, nullptr, nullptr, true};
                    }
                    else if (L2_MAC_Pivot_Trend == 1)
                    {
                        if (SEMC3 < MAC3 && (SEMC1 < MAC1 || SEML2 < MAL2))
                        {
                            return Trigger{8.2769, 0, nullptr, nullptr, true};
                        }
                        else
                        {
                            return Trigger{8.276, 0, nullptr, nullptr, true};
                        }
                    }
                    else
                    {
                        return Trigger{8.271, 0, nullptr, nullptr, true};
                    }
                }
            }
        }

        return Trigger{0, 0, nullptr, nullptr, true};
    
}
}