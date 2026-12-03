#include "discovery_station/ui.hpp"

#include <array>
#include <cctype>
#include <cstdint>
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
void draw_texture_contain(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& target) {
    if (!texture) return;
    int w=0,h=0;
    if (SDL_QueryTexture(texture,nullptr,nullptr,&w,&h)!=0 || w<=0 || h<=0) return;
    const float scale=std::min(static_cast<float>(target.w)/w,static_cast<float>(target.h)/h);
    const int dw=std::max(1,static_cast<int>(w*scale));
    const int dh=std::max(1,static_cast<int>(h*scale));
    SDL_Rect dst{target.x+(target.w-dw)/2,target.y+(target.h-dh)/2,dw,dh};
    SDL_RenderCopy(renderer,texture,nullptr,&dst);
}
std::string clipped(const std::string& s,std::size_t n){
    if(s.size()<=n) return s;
    if(n<=3) return s.substr(0,n);
    return s.substr(0,n-3)+"...";
}
const char* feedback_label(int value){
    switch(value){
    case 1:return "INTERESTED";
    case 2:return "MAYBE";
    case 3:return "PLAYED";
    case 4:return "ENJOYED";
    case 5:return "DISLIKED";
    default:return "NOT RATED";
    }
}
} // namespace

void draw_discover(SDL_Renderer* renderer,const std::vector<LocalGame>& games,
                   std::size_t selected_game,std::size_t first_visible,
                   const std::array<SDL_Texture*,3>& screenshots,
                   const std::array<SDL_Texture*,3>& thumbnails,
                   const std::map<std::string,int>& feedback){
    const SDL_Color cyan{0,235,255,255}, magenta{255,40,190,255};
    const SDL_Color purple{130,70,255,255}, yellow{255,220,40,255};
    const SDL_Color muted{145,150,175,255};
    fill(renderer,SDL_Rect{14,12,612,34},SDL_Color{18,18,34,255});
    draw_text_stub(renderer,26,24,"DISCOVERY STATION",2,cyan);
    draw_text_stub(renderer,26,62,"DISCOVER",2,cyan);
    draw_text_stub(renderer,150,62,"MY TASTE",2,muted);
    fill(renderer,SDL_Rect{20,88,78,3},cyan);
    draw_text_stub(renderer,24,108,"YOUR SCRAPED GAMES",2,yellow);
    const std::string count=std::to_string(games.size())+" GAMES";
    draw_text_stub(renderer,500,112,count.c_str(),1,cyan);
    if(games.empty()){
        fill(renderer,SDL_Rect{20,145,600,245},SDL_Color{17,18,32,255});
        outline(renderer,SDL_Rect{20,145,600,245},magenta);
        draw_text_stub(renderer,42,184,"NO LOCAL GAMELIST ENTRIES FOUND",2,SDL_Color{240,240,255,255});
        draw_text_stub(renderer,42,224,"EXPECTED: /USERDATA/ROMS/<SYSTEM>/GAMELIST.XML",1,cyan);
        draw_text_stub(renderer,42,254,"CHECK YOUR KNULLI SCRAPE ON THE SD CARD",1,muted);
        draw_text_stub(renderer,42,284,"ROM PATH OVERRIDE: DISCOVERY_STATION_ROMS",1,muted);
    }else{
        const SDL_Color borders[3]={cyan,magenta,purple};
        for(int slot=0;slot<3;++slot){
            const std::size_t index=first_visible+static_cast<std::size_t>(slot);
            if(index>=games.size()) break;
            const LocalGame& game=games[index];
            const int x=20+slot*204;
            const bool selected=index==selected_game;
            fill(renderer,SDL_Rect{x,138,188,266},SDL_Color{17,18,32,255});
            outline(renderer,SDL_Rect{x-1,137,190,268},selected?yellow:borders[slot]);
            fill(renderer,SDL_Rect{x+9,147,170,150},SDL_Color{22,24,48,255});
            SDL_Texture* shot=screenshots[static_cast<std::size_t>(slot)];
            if(shot) draw_texture_contain(renderer,shot,SDL_Rect{x+12,150,164,144});
            else draw_text_stub(renderer,x+18,206,"NO SCRAPE ART",1,muted);
            SDL_Texture* thumb=thumbnails[static_cast<std::size_t>(slot)];
            if(thumb){
                fill(renderer,SDL_Rect{x+129,214,49,79},SDL_Color{4,5,12,255});
                draw_texture_contain(renderer,thumb,SDL_Rect{x+132,217,43,73});
                outline(renderer,SDL_Rect{x+129,214,49,79},cyan);
            }
            const std::string title=clipped(game.name,17);
            const std::string genre=clipped(game.genre.empty()?game.system:game.genre,22);
            const std::string system=clipped(game.system,20);
            draw_text_stub(renderer,x+10,310,title.c_str(),2,SDL_Color{240,240,255,255});
            draw_text_stub(renderer,x+10,336,genre.c_str(),1,muted);
            draw_text_stub(renderer,x+10,353,system.c_str(),1,cyan);
            const auto found=feedback.find(local_game_key(game));
            const int value=found==feedback.end()?0:found->second;
            draw_text_stub(renderer,x+10,378,feedback_label(value),1,
                           value==0?yellow:SDL_Color{80,255,140,255});
            if(selected) outline(renderer,SDL_Rect{x+5,302,178,91},yellow);
        }
        const std::string position=std::to_string(selected_game+1)+"/"+std::to_string(games.size());
        draw_text_stub(renderer,560,425,position.c_str(),1,cyan);
    }
    draw_text_stub(renderer,24,423,"B: INTERESTED  X: MAYBE  Y: PLAYED  A: DISLIKE",1,cyan);
    draw_text_stub(renderer,24,438,"IMAGES FROM YOUR LOCAL KNULLI SCRAPE",1,muted);
}
void draw_my_taste(SDL_Renderer* renderer,int selected_taste,const std::array<int,5>& values){
    const SDL_Color cyan{0,235,255,255},magenta{255,40,190,255};
    const SDL_Color purple{130,70,255,255},yellow{255,220,40,255},green{80,255,140,255};
    const SDL_Color muted{145,150,175,255};
    fill(renderer,SDL_Rect{14,12,612,34},SDL_Color{18,18,34,255});
    draw_text_stub(renderer,26,24,"DISCOVERY STATION",2,cyan);
    draw_text_stub(renderer,26,62,"DISCOVER",2,SDL_Color{120,125,155,255});
    draw_text_stub(renderer,150,62,"MY TASTE",2,cyan);
    fill(renderer,SDL_Rect{146,88,90,3},cyan);
    draw_text_stub(renderer,24,112,"YOUR TASTE PROFILE",2,yellow);
    draw_text_stub(renderer,24,145,"ADVENTURE",1,cyan);
    draw_text_stub(renderer,24,190,"STORY / NARRATIVE",1,magenta);
    draw_text_stub(renderer,24,235,"PUZZLE / MYSTERY",1,purple);
    draw_text_stub(renderer,24,280,"SCI-FI / SPECULATIVE",1,green);
    draw_text_stub(renderer,24,325,"CLASSIC / RETRO",1,yellow);
    const SDL_Color colours[]={cyan,magenta,purple,green,yellow};
    const int starts[]={142,187,232,277,322};
    for(int i=0;i<5;++i){
        const std::string val=std::to_string(values[static_cast<std::size_t>(i)])+"%";
        draw_text_stub(renderer,580,starts[i],val.c_str(),1,colours[i]);
        SDL_Rect track{220,starts[i]-3,330,16};
        fill(renderer,track,SDL_Color{35,35,55,255});
        fill(renderer,SDL_Rect{220,starts[i]-3,values[static_cast<std::size_t>(i)]*3,16},colours[i]);
        outline(renderer,track,i==selected_taste?yellow:SDL_Color{85,90,120,255});
    }
    draw_text_stub(renderer,24,388,"LEFT/RIGHT ADJUSTS THE SELECTED WEIGHT",1,muted);
    draw_text_stub(renderer,24,414,"B RESETS SELECTED WEIGHT TO 50%",1,cyan);
}
} // namespace discovery_station::ui
