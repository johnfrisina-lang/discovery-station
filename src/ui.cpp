#include "discovery_station/ui.hpp"

#include <array>
#include <cctype>
#include <cstdint>
#include <algorithm>
#include <string>
#include <vector>
#include <algorithm>
#include <string>
#include <string>
#include <algorithm>

namespace discovery_station::ui {
namespace {

using Glyph = std::array<std::uint8_t, 7>;

// Compact 4x7 pixel font. The left-most pixel is bit 3 of each row.
// Keeping the font in the executable avoids SDL_ttf or external font files
// on the handheld.
Glyph glyph_for(char input) {
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(input)));
    switch (c) {
    case 'A': return {0b0110,0b1001,0b1001,0b1111,0b1001,0b1001,0b1001};
    case 'B': return {0b1110,0b1001,0b1001,0b1110,0b1001,0b1001,0b1110};
    case 'C': return {0b0111,0b1000,0b1000,0b1000,0b1000,0b1000,0b0111};
    case 'D': return {0b1110,0b1001,0b1001,0b1001,0b1001,0b1001,0b1110};
    case 'E': return {0b1111,0b1000,0b1000,0b1110,0b1000,0b1000,0b1111};
    case 'F': return {0b1111,0b1000,0b1000,0b1110,0b1000,0b1000,0b1000};
    case 'G': return {0b0111,0b1000,0b1000,0b1011,0b1001,0b1001,0b0111};
    case 'H': return {0b1001,0b1001,0b1001,0b1111,0b1001,0b1001,0b1001};
    case 'I': return {0b1111,0b0110,0b0110,0b0110,0b0110,0b0110,0b1111};
    case 'J': return {0b0011,0b0001,0b0001,0b0001,0b1001,0b1001,0b0110};
    case 'K': return {0b1001,0b1010,0b1100,0b1100,0b1010,0b1010,0b1001};
    case 'L': return {0b1000,0b1000,0b1000,0b1000,0b1000,0b1000,0b1111};
    case 'M': return {0b1001,0b1111,0b1111,0b1001,0b1001,0b1001,0b1001};
    case 'N': return {0b1001,0b1101,0b1101,0b1011,0b1011,0b1011,0b1001};
    case 'O': return {0b0110,0b1001,0b1001,0b1001,0b1001,0b1001,0b0110};
    case 'P': return {0b1110,0b1001,0b1001,0b1110,0b1000,0b1000,0b1000};
    case 'Q': return {0b0110,0b1001,0b1001,0b1001,0b1011,0b1010,0b0101};
    case 'R': return {0b1110,0b1001,0b1001,0b1110,0b1010,0b1001,0b1001};
    case 'S': return {0b0111,0b1000,0b1000,0b0110,0b0001,0b0001,0b1110};
    case 'T': return {0b1111,0b0110,0b0110,0b0110,0b0110,0b0110,0b0110};
    case 'U': return {0b1001,0b1001,0b1001,0b1001,0b1001,0b1001,0b0110};
    case 'V': return {0b1001,0b1001,0b1001,0b1001,0b1001,0b0110,0b0110};
    case 'W': return {0b1001,0b1001,0b1001,0b1111,0b1111,0b1111,0b1001};
    case 'X': return {0b1001,0b1001,0b0110,0b0110,0b0110,0b1001,0b1001};
    case 'Y': return {0b1001,0b1001,0b0110,0b0110,0b0110,0b0110,0b0110};
    case 'Z': return {0b1111,0b0001,0b0010,0b0110,0b1000,0b1000,0b1111};
    case '0': return {0b0110,0b1001,0b1011,0b1101,0b1001,0b1001,0b0110};
    case '1': return {0b0010,0b0110,0b0010,0b0010,0b0010,0b0010,0b0111};
    case '2': return {0b1110,0b0001,0b0001,0b0110,0b1000,0b1000,0b1111};
    case '3': return {0b1110,0b0001,0b0001,0b0110,0b0001,0b0001,0b1110};
    case '4': return {0b1001,0b1001,0b1001,0b1111,0b0001,0b0001,0b0001};
    case '5': return {0b1111,0b1000,0b1000,0b1110,0b0001,0b0001,0b1110};
    case '6': return {0b0111,0b1000,0b1000,0b1110,0b1001,0b1001,0b0110};
    case '7': return {0b1111,0b0001,0b0010,0b0010,0b0100,0b0100,0b0100};
    case '8': return {0b0110,0b1001,0b1001,0b0110,0b1001,0b1001,0b0110};
    case '9': return {0b0110,0b1001,0b1001,0b0111,0b0001,0b0001,0b1110};
    case ':': return {0b0000,0b0110,0b0110,0b0000,0b0110,0b0110,0b0000};
    case '.': return {0b0000,0b0000,0b0000,0b0000,0b0000,0b0110,0b0110};
    case ',': return {0b0000,0b0000,0b0000,0b0000,0b0110,0b0110,0b0100};
    case '-': return {0b0000,0b0000,0b0000,0b1111,0b0000,0b0000,0b0000};
    case '/': return {0b0001,0b0001,0b0010,0b0010,0b0100,0b1000,0b1000};
    case '>': return {0b1000,0b0100,0b0010,0b0001,0b0010,0b0100,0b1000};
    case '<': return {0b0001,0b0010,0b0100,0b1000,0b0100,0b0010,0b0001};
    case '?': return {0b1110,0b0001,0b0001,0b0110,0b0100,0b0000,0b0100};
    case '!': return {0b0110,0b0110,0b0110,0b0110,0b0110,0b0000,0b0110};
    case '+': return {0b0000,0b0010,0b0010,0b1111,0b0010,0b0010,0b0000};
    case '%': return {0b1001,0b0010,0b0100,0b1001,0b1001,0b0000,0b0000};
    case '_': return {0b0000,0b0000,0b0000,0b0000,0b0000,0b0000,0b1111};
    case ' ': return {0,0,0,0,0,0,0};
    default:  return {0b1111,0b1001,0b0010,0b0100,0b0010,0b1001,0b1111};
    }
}

void fill(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}

void outline(SDL_Renderer* renderer, SDL_Rect rect, SDL_Color colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderDrawRect(renderer, &rect);
}

} // namespace

// Draw crisp, scaled 4x7 bitmap glyphs. No external font library or assets needed.
void draw_text_stub(SDL_Renderer* renderer, int x, int y, const char* text, int scale,
                    SDL_Color colour) {
    if (!text || scale < 1) return;

    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    int cursor = x;
    for (const char* p = text; *p; ++p) {
        const Glyph glyph = glyph_for(*p);
        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 4; ++column) {
                const auto mask = static_cast<std::uint8_t>(1u << (3 - column));
                if ((glyph[static_cast<std::size_t>(row)] & mask) != 0) {
                    SDL_Rect pixel{cursor + column * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
        cursor += 5 * scale;
    }
}

namespace {
void draw_image(SDL_Renderer* renderer,SDL_Texture* image,const SDL_Rect& target){
    if(!image)return;
    int w=0,h=0;
    if(SDL_QueryTexture(image,nullptr,nullptr,&w,&h)!=0||w<=0||h<=0)return;
    const float scale=std::min(static_cast<float>(target.w)/w,static_cast<float>(target.h)/h);
    const int dw=std::max(1,static_cast<int>(w*scale)),dh=std::max(1,static_cast<int>(h*scale));
    SDL_Rect dst{target.x+(target.w-dw)/2,target.y+(target.h-dh)/2,dw,dh};
    SDL_RenderCopy(renderer,image,nullptr,&dst);
}
std::string clip(const std::string& s,std::size_t n){
    if(s.size()<=n)return s;
    return n<=3?s.substr(0,n):s.substr(0,n-3)+"...";
}
void header(SDL_Renderer* r,const char* subtitle,bool taste=false){
    const SDL_Color cyan{0,235,255,255},muted{120,125,155,255};
    fill(r,SDL_Rect{14,12,612,34},SDL_Color{18,18,34,255});
    draw_text_stub(r,26,24,"DISCOVERY STATION",2,cyan);
    draw_text_stub(r,26,62,"DISCOVER",2,taste?muted:cyan);
    draw_text_stub(r,150,62,"MY TASTE",2,taste?cyan:muted);
    fill(r,taste?SDL_Rect{146,88,90,3}:SDL_Rect{20,88,78,3},cyan);
    draw_text_stub(r,24,105,subtitle,1,SDL_Color{255,220,40,255});
}
void draw_card(SDL_Renderer* r,const LocalGame& game,SDL_Texture* image,
               const SDL_Rect& card,bool selected,const char* status,
               const std::string& detail,SDL_Color border){
    fill(r,card,SDL_Color{17,18,32,255});
    SDL_Rect border_rect{card.x-1,card.y-1,card.w+2,card.h+2};
    outline(r,border_rect,border);
    if(selected){
        SDL_Rect selection{card.x+3,card.y+3,card.w-6,card.h-6};
        outline(r,selection,SDL_Color{255,220,40,255});
    }
    SDL_Rect art{card.x+8,card.y+8,card.w-16,card.h/2};
    fill(r,art,SDL_Color{22,24,48,255});
    if(image)draw_image(r,image,SDL_Rect{art.x+2,art.y+2,art.w-4,art.h-4});
    else draw_text_stub(r,art.x+10,art.y+art.h/2-3,"NO SCRAPE ART",1,SDL_Color{145,150,175,255});
    const std::string name=clip(game.name,18);
    const std::string genre=clip(game.genre.empty()?game.system:game.genre,23);
    const std::string system=clip(game.system,20);
    draw_text_stub(r,card.x+9,card.y+card.h/2+10,name.c_str(),2,SDL_Color{240,240,255,255});
    draw_text_stub(r,card.x+9,card.y+card.h/2+34,genre.c_str(),1,SDL_Color{145,150,175,255});
    draw_text_stub(r,card.x+9,card.y+card.h/2+50,system.c_str(),1,SDL_Color{0,235,255,255});
    if(status)draw_text_stub(r,card.x+9,card.y+card.h-30,status,1,SDL_Color{255,220,40,255});
    draw_text_stub(r,card.x+9,card.y+card.h-14,detail.c_str(),1,SDL_Color{80,255,140,255});
}
const char* feedback_text(int v){
    switch(v){case 1:return "INTERESTED";case 2:return "MAYBE";case 3:return "PLAYED";
    case 4:return "ENJOYED";case 5:return "DISLIKED";default:return "UNRATED";}
}
}

void draw_recommendations(SDL_Renderer* renderer,const std::vector<LocalGame>& games,
    const std::vector<Recommendation>& recommendations,std::size_t selected,
    const std::array<SDL_Texture*,3>& images,const std::map<std::string,int>& feedback){
    header(renderer,"FOR YOU   /   RECOMMENDATIONS");
    draw_text_stub(renderer,24,126,"RANKED USING YOUR TASTE PROFILE",1,SDL_Color{0,235,255,255});
    draw_text_stub(renderer,390,126,"START: BROWSE A-Z",1,SDL_Color{145,150,175,255});
    if(recommendations.empty()){
        fill(renderer,SDL_Rect{20,158,600,235},SDL_Color{17,18,32,255});
        SDL_Rect frame{20,158,600,235};outline(renderer,frame,SDL_Color{255,40,190,255});
        draw_text_stub(renderer,42,195,"NO STRONG MATCHES FOUND",2,SDL_Color{240,240,255,255});
        draw_text_stub(renderer,42,238,"TRY ADJUSTING YOUR TASTE SLIDERS",1,SDL_Color{0,235,255,255});
        draw_text_stub(renderer,42,264,"OR RATE A FEW GAMES AS ENJOYED / DISLIKED",1,SDL_Color{145,150,175,255});
        draw_text_stub(renderer,42,300,"RANKING USES GAMES IN YOUR LOCAL COLLECTION",1,SDL_Color{145,150,175,255});
    }else{
        const std::size_t first=selected>1?selected-1:0;
        const SDL_Color borders[3]={{0,235,255,255},{255,40,190,255},{130,70,255,255}};
        for(int slot=0;slot<3;++slot){
            const std::size_t pos=first+static_cast<std::size_t>(slot);
            if(pos>=recommendations.size())break;
            const auto& rec=recommendations[pos];
            if(rec.game_index>=games.size())continue;
            const auto& game=games[rec.game_index];
            const auto fb=feedback.find(local_game_key(game));
            const int value=fb==feedback.end()?0:fb->second;
            draw_card(renderer,game,images[static_cast<std::size_t>(slot)],
                SDL_Rect{20+slot*204,150,188,250},pos==selected,feedback_text(value),
                clip(rec.reason,22),borders[slot]);
            const std::string score="MATCH "+std::to_string(rec.score);
            draw_text_stub(renderer,30+slot*204,410,score.c_str(),1,SDL_Color{255,220,40,255});
        }
        const std::string pos=std::to_string(selected+1)+"/"+std::to_string(recommendations.size());
        draw_text_stub(renderer,560,435,pos.c_str(),1,SDL_Color{0,235,255,255});
    }
    draw_text_stub(renderer,12,456,"LEFT/RIGHT MOVE  B INTERESTED  X MAYBE  Y PLAYED  A DISLIKE  L2 ENJOYED",1,
                   SDL_Color{145,220,240,255});
}

void draw_browse_list(SDL_Renderer* renderer,const std::vector<LocalGame>& games,
    const std::vector<std::size_t>& indices,std::size_t selected,std::size_t first,
    SDL_Texture* selected_image){
    header(renderer,"BROWSE A-Z   /   INSTALLED GAMES");
    draw_text_stub(renderer,24,126,"GAME",1,SDL_Color{0,235,255,255});
    draw_text_stub(renderer,290,126,"SYSTEM",1,SDL_Color{0,235,255,255});
    fill(renderer,SDL_Rect{374,128,2,300},SDL_Color{38,42,68,255});
    for(std::size_t row=0;row<10;++row){
        const std::size_t pos=first+row;
        if(pos>=indices.size())break;
        const std::size_t idx=indices[pos];if(idx>=games.size())continue;
        const int y=145+static_cast<int>(row)*28;
        if(pos==selected){
            fill(renderer,SDL_Rect{18,y-3,345,25},SDL_Color{28,55,86,255});
            outline(renderer,SDL_Rect{18,y-3,345,25},SDL_Color{255,220,40,255});
        }
        const std::string name=clip(games[idx].name,31),system=clip(games[idx].system,12);
        draw_text_stub(renderer,26,y+3,name.c_str(),1,
            pos==selected?SDL_Color{255,255,255,255}:SDL_Color{175,185,205,255});
        draw_text_stub(renderer,292,y+3,system.c_str(),1,SDL_Color{0,210,230,255});
    }
    if(selected<indices.size()&&indices[selected]<games.size()){
        const auto& game=games[indices[selected]];
        fill(renderer,SDL_Rect{390,143,230,245},SDL_Color{17,18,32,255});
        outline(renderer,SDL_Rect{390,143,230,245},SDL_Color{130,70,255,255});
        if(selected_image)draw_image(renderer,selected_image,SDL_Rect{400,153,210,130});
        else draw_text_stub(renderer,415,212,"NO SCRAPE ART",1,SDL_Color{145,150,175,255});
        const std::string name=clip(game.name,30),genre=clip(game.genre.empty()?game.system:game.genre,30);
        draw_text_stub(renderer,402,294,name.c_str(),1,SDL_Color{240,240,255,255});
        draw_text_stub(renderer,402,316,genre.c_str(),1,SDL_Color{0,235,255,255});
        draw_text_stub(renderer,402,340,"PRESS B FOR CARD VIEW",1,SDL_Color{255,220,40,255});
    }
    const std::string count=std::to_string(indices.size())+" GAMES";
    draw_text_stub(renderer,24,435,count.c_str(),1,SDL_Color{255,220,40,255});
    draw_text_stub(renderer,12,456,"UP/DOWN SELECT  B EXPAND  A FOR YOU  START: RECOMMENDATIONS",1,
                   SDL_Color{145,220,240,255});
}

void draw_browse_expanded(SDL_Renderer* renderer,const std::vector<LocalGame>& games,
    const std::vector<std::size_t>& indices,std::size_t selected,
    const std::array<SDL_Texture*,3>& images,const std::map<std::string,int>& feedback){
    header(renderer,"BROWSE A-Z   /   HORIZONTAL GAME STRIP");
    if(indices.empty())draw_text_stub(renderer,35,200,"NO LOCAL GAMES FOUND",2,SDL_Color{255,40,190,255});
    else{
        const std::size_t first=selected>1?selected-1:0;
        const SDL_Color borders[3]={{0,235,255,255},{255,40,190,255},{130,70,255,255}};
        for(int slot=0;slot<3;++slot){
            const std::size_t pos=first+static_cast<std::size_t>(slot);
            if(pos>=indices.size())break;
            const std::size_t idx=indices[pos];if(idx>=games.size())continue;
            const auto fb=feedback.find(local_game_key(games[idx]));
            const int value=fb==feedback.end()?0:fb->second;
            draw_card(renderer,games[idx],images[static_cast<std::size_t>(slot)],
                SDL_Rect{20+slot*204,148,188,254},pos==selected,feedback_text(value),
                "A-Z COLLECTION",borders[slot]);
        }
        const std::string pos=std::to_string(selected+1)+"/"+std::to_string(indices.size());
        draw_text_stub(renderer,560,432,pos.c_str(),1,SDL_Color{0,235,255,255});
    }
    draw_text_stub(renderer,12,456,"LEFT/RIGHT BROWSE  B INTERESTED  A BACK TO A-Z LIST",1,
                   SDL_Color{145,220,240,255});
}

void draw_my_taste(SDL_Renderer* renderer,int selected_taste,const std::array<int,5>& values){
    const SDL_Color cyan{0,235,255,255},magenta{255,40,190,255};
    const SDL_Color purple{130,70,255,255},yellow{255,220,40,255},green{80,255,140,255};
    header(renderer,"YOUR TASTE PROFILE",true);
    const char* names[]={"ADVENTURE","STORY / NARRATIVE","PUZZLE / MYSTERY","SCI-FI / SPECULATIVE","CLASSIC / RETRO"};
    const SDL_Color colours[]={cyan,magenta,purple,green,yellow};
    const int y[]={156,207,258,309,360};
    for(int i=0;i<5;++i){
        draw_text_stub(renderer,24,y[i],names[i],1,colours[i]);
        const std::string value=std::to_string(values[static_cast<std::size_t>(i)])+"%";
        draw_text_stub(renderer,574,y[i],value.c_str(),1,colours[i]);
        SDL_Rect track{220,y[i]-4,330,17};
        fill(renderer,track,SDL_Color{35,35,55,255});
        fill(renderer,SDL_Rect{220,y[i]-4,values[static_cast<std::size_t>(i)]*3,17},colours[i]);
        outline(renderer,track,i==selected_taste?yellow:SDL_Color{85,90,120,255});
    }
    draw_text_stub(renderer,24,416,"THESE WEIGHTS CHANGE YOUR FOR-YOU RANKINGS",1,cyan);
    draw_text_stub(renderer,12,456,"UP/DOWN SELECT  LEFT/RIGHT ADJUST  B RESET  A DISCOVER",1,
                   SDL_Color{145,220,240,255});
}
} // namespace discovery_station::ui
