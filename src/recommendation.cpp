#include "discovery_station/recommendation.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

namespace discovery_station {
namespace {
using Terms = std::vector<std::string>;
const std::array<Terms,5> kTerms{{
    {"adventure","quest","exploration","role-playing","role playing","rpg","metroidvania","point-and-click","point and click","platform adventure"},
    {"story","narrative","visual novel","interactive fiction","dialogue","character-driven","plot","cinematic","story-rich"},
    {"puzzle","mystery","detective","investigation","logic","riddle","brain teaser","escape room","hidden object"},
    {"sci-fi","sci fi","science fiction","space","cyberpunk","futuristic","alien","robot","mecha","time travel","post-apocalyptic","future"},
    {"classic","retro","arcade","8-bit","16-bit","coin-op","coin op","old-school","old school"}
}};
const std::array<const char*,5> kNames{{"ADVENTURE","STORY","PUZZLE / MYSTERY","SCI-FI","CLASSIC / RETRO"}};

std::string lower(std::string s) {
    std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    return s;
}
bool contains_any(const std::string& text,const Terms& terms,int* matches=nullptr) {
    int n=0;
    for(const auto& term:terms) if(text.find(term)!=std::string::npos) ++n;
    if(matches) *matches=n;
    return n>0;
}
std::array<float,5> fit_for(const LocalGame& g) {
    const std::string name=lower(g.name);
    const std::string genre=lower(g.genre);
    const std::string desc=lower(g.description);
    const std::string metadata=lower(g.developer+" "+g.publisher);
    std::array<float,5> fit{};
    for(std::size_t i=0;i<fit.size();++i) {
        int genre_hits=0, name_hits=0, desc_hits=0, maker_hits=0;
        contains_any(genre,kTerms[i],&genre_hits);
        contains_any(name,kTerms[i],&name_hits);
        contains_any(desc,kTerms[i],&desc_hits);
        contains_any(metadata,kTerms[i],&maker_hits);
        float value=0.0F;
        if(genre_hits) value=0.78F+std::min(0.16F,0.05F*static_cast<float>(genre_hits-1));
        value=std::max(value,std::min(0.62F,0.25F*static_cast<float>(desc_hits)));
        value=std::max(value,std::min(0.45F,0.22F*static_cast<float>(name_hits)));
        value=std::max(value,std::min(0.20F,0.10F*static_cast<float>(maker_hits)));
        fit[i]=value;
    }
    // Older release dates are a direct, transparent signal for the classic/retro weight.
    if(g.release_date.size()>=4) {
        try {
            const int year=std::stoi(g.release_date.substr(0,4));
            if(year>0 && year<=1999) fit[4]=std::max(fit[4],0.95F);
            else if(year>=2000 && year<=2009) fit[4]=std::max(fit[4],0.58F);
        } catch(...) {}
    }
    return fit;
}
int feedback_value(const LocalGame& g,const std::map<std::string,int>& feedback) {
    const auto it=feedback.find(local_game_key(g));
    return it==feedback.end()?0:it->second;
}
}

std::vector<Recommendation> build_recommendations(
    const std::vector<LocalGame>& games,
    const std::map<std::string,int>& feedback,
    const std::array<int,5>& manual_weights) {

    std::vector<std::array<float,5>> fits;
    fits.reserve(games.size());
    for(const auto& game:games) fits.push_back(fit_for(game));

    std::array<float,5> weights{};
    for(std::size_t c=0;c<weights.size();++c)
        weights[c]=static_cast<float>(std::clamp(manual_weights[c],0,100));

    // Feedback changes the inferred profile for other titles. Enjoyed and
    // Disliked are deliberately stronger than Interested and Maybe.
    for(std::size_t i=0;i<games.size();++i) {
        const int value=feedback_value(games[i],feedback);
        float influence=0.0F;
        if(value==1) influence=4.0F;
        else if(value==2) influence=1.5F;
        else if(value==4) influence=12.0F;
        else if(value==5) influence=-16.0F;
        for(std::size_t c=0;c<weights.size();++c)
            weights[c]=std::clamp(weights[c]+influence*fits[i][c],0.0F,100.0F);
    }

    float total=std::accumulate(weights.begin(),weights.end(),0.0F);
    if(total<1.0F) { weights.fill(50.0F); total=250.0F; }

    std::vector<Recommendation> out;
    for(std::size_t i=0;i<games.size();++i) {
        const int value=feedback_value(games[i],feedback);
        // Don't recommend titles the player explicitly disliked or already
        // marked as played/enjoyed. Their feedback still trains the profile.
        if(value==3 || value==4 || value==5) continue;

        float weighted=0.0F;
        for(std::size_t c=0;c<weights.size();++c) weighted+=weights[c]*fits[i][c];
        const float fit_score=weighted/total;
        const float metadata_rating=std::clamp(games[i].rating,0.0F,1.0F);
        float score=82.0F*fit_score+18.0F*metadata_rating;

        if(games[i].play_count>0) score-=std::min(12.0F,2.0F*games[i].play_count);
        if(value==1) score+=6.0F;
        else if(value==2) score+=2.0F;
        score=std::clamp(score,0.0F,100.0F);

        // Filter out weak matches; the recommendation page is not just a
        // re-sorted copy of the whole installed library.
        if(score<18.0F || fit_score<0.12F) continue;

        std::array<std::pair<float,std::size_t>,5> rank{};
        for(std::size_t c=0;c<5;++c) rank[c]={fits[i][c]*weights[c],c};
        std::sort(rank.begin(),rank.end(),[](const auto& a,const auto& b){return a.first>b.first;});
        std::string reason;
        for(const auto& r:rank) {
            if(r.first<8.0F) continue;
            if(!reason.empty()) reason+=" + ";
            reason+=kNames[r.second];
            if(reason.size()>28) break;
        }
        if(reason.empty()) reason="MATCHES YOUR PROFILE";
        out.push_back({i,static_cast<int>(std::lround(score)),reason});
    }

    std::sort(out.begin(),out.end(),[](const Recommendation& a,const Recommendation& b){
        if(a.score!=b.score) return a.score>b.score;
        return a.game_index<b.game_index;
    });
    return out;
}
} // namespace discovery_station
