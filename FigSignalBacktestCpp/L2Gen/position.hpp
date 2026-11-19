#pragma once
#include "position_inputs.hpp"
#include <charconv>
#include <optional>
#include <string>
#include <stdexcept>

namespace fig::l2 {
struct Candidate {
    double basic, value, side;
};
inline std::string json_number(double number) {
    char buffer[64];
    auto result=std::to_chars(buffer,buffer+sizeof(buffer),number,std::chars_format::fixed);
    if(result.ec!=std::errc{}) throw std::runtime_error("Cannot encode L2 trigger number");
    return {buffer,result.ptr};
}
inline std::string candidate_fields(const Candidate& c) {
    return "\"BasicTrigger\":"+json_number(c.basic)+",\"TriggerValue\":"+json_number(c.value)+",\"Side\":"+json_number(c.side);
}
inline std::string candidate_snapshot(const std::optional<Candidate>& selected,double side,bool evaluated,
                                      const std::vector<Candidate>& candidates) {
    std::string json="{\"Selected\":";
    json+=selected?"{"+candidate_fields(*selected)+"}":"null";
    json+=",\"PositionSide\":"+json_number(side)+",\"CandidatesEvaluated\":"+(evaluated?"true":"false")+",\"Candidates\":[";
    for(size_t i=0;i<candidates.size();++i) {
        if(i) json+=',';
        json+="{\"Order\":"+std::to_string(i+1)+","+candidate_fields(candidates[i])+"}";
    }
    json+=R"(],"Type":"TriggerCandidates","SchemaVersion":1,"Display":{"Mode":"DetailsPanel","SelectedField":"Selected","ItemsField":"Candidates","OrderField":"Order","Columns":["Order","BasicTrigger","TriggerValue","Side"]}})";
    return json;
}

class Position {
    PositionState state_{};
    std::optional<Trigger> selected_;
    std::vector<Trigger> alternatives_;
    std::string snapshot_;

    bool select(const Context& ctx, int signal,std::vector<Candidate>& visible) {
        if(signal!=1 || (state_.basicTrigger_DL1!=0 && (state_.Side!=0 || state_.trigger_DL1!=0))) return false;
        bool initializing=state_.basicTrigger_DL1==0;
        auto basics=initializing ? basic_triggers(ctx,true) : std::vector<double>{state_.basicTrigger_DL1};
        std::optional<Trigger> first;
        for(auto basic:basics) {
            auto trigger=trigger_value(ctx,basic);
            if(!first) first=trigger;
            auto add=[&](const Trigger& candidate) {
                if(candidate.side!=0) visible.push_back({basic,candidate.value,candidate.side});
            };
            if(trigger.side_candidates.empty()) add(trigger);
            else for(auto& candidate:trigger.side_candidates) add(candidate);
        }
        if(!first) return true;
        if(initializing) { state_.basicTrigger_DL1=basics.front(); state_.firsttime=1; }
        if(state_.basicTrigger_DL1>0 && state_.Side==0 && state_.trigger_DL1==0) {
            state_.trigger_DL1=first->value;
            alternatives_=first->side_candidates;
            if(alternatives_.empty()) alternatives_.push_back(*first);
            selected_=std::move(first);
        }
        return true;
    }
public:
    template<class Bar> void process(Bar& bar,const Bar* previous) {
        std::vector<Candidate> visible;
        bool evaluated=false;
        const auto prior=state_;
        if(previous) {
            auto ctx=position_inputs(bar,*previous);
            int signal=static_cast<int>(bar.get("L2_SIGNAL"));
            reset_switches(state_,prior,ctx,signal);
            if(state_.trigger_DL1==0 && state_.Side==0) { selected_.reset(); alternatives_.clear(); }
            evaluated=select(ctx,signal,visible);
            RuleFrame frame{true,predicate_inputs(bar),predicate_inputs(*previous)};
            if(state_.Side==0) {
                if(selected_ && selected_->value!=0 && selected_->value==state_.trigger_DL1 && bar.low>ctx.MAL2) {
                    for(const auto& t:alternatives_) {
                        auto counter=state_.SideCounter;
                        if(t.side!=0 && (!t.require_zero || counter==0) && (!t.start_rule || t.start_rule(frame,counter))) {
                            state_.Side=t.side; state_.SideCounter=counter; selected_=t; break;
                        }
                    }
                }
            } else {
                auto counter=state_.SideCounter;
                bool stopped=selected_ && selected_->stop_rule && selected_->stop_rule(frame,counter);
                if(stopped) state_.SideCounter=counter;
                if(stopped || signal==0) state_.Side=0;
            }
            publish_state(bar,state_,ctx);
        }
        bar.set("L2Long_SIDE",std::max(0.,state_.Side));
        bar.set("L2Short_SIDE",std::min(0.,state_.Side));
        if (!(state_.Side!=0 && prior.Side!=0 && (state_.Side>0)==(prior.Side>0))) {
            std::optional<Candidate> chosen;
            if(selected_) chosen=Candidate{state_.basicTrigger_DL1,state_.trigger_DL1,selected_->side};
            snapshot_=candidate_snapshot(chosen,state_.Side,evaluated,visible);
        }
        bar.json("L2_TRIGGERCANDIDATES",snapshot_);
    }
};
}
