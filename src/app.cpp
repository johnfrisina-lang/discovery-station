#include "discovery_station/app.hpp"
#include "discovery_station/image_loader.hpp"
#include "discovery_station/local_library.hpp"
#include "discovery_station/ui.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <numeric>
#include <sstream>
#include <string>

namespace discovery_station {
namespace {
constexpr int kAxisDeadZone=16000;
constexpr Uint32 kAxisRepeatMs=170;
constexpr Uint32 kTriggerRepeatMs=450;
std::string lower_copy(std::string value){
    std::transform(value.begin(),value.end(),value.begin(),
        [](unsigned char c){return static_cast<char>(std::tolower(c));});
    return value;
}
}

App::~App(){shutdown();}

bool App::initialise(){
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_JOYSTICK|SDL_INIT_EVENTS)!=0){
        std::fprintf(stderr,"SDL initialisation failed: %s\n",SDL_GetError());
        return false;
    }
    SDL_GameControllerEventState(SDL_ENABLE);
    SDL_JoystickEventState(SDL_ENABLE);

    window_=SDL_CreateWindow("Discovery Station",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
        ui::kLogicalWidth,ui::kLogicalHeight,SDL_WINDOW_FULLSCREEN_DESKTOP);
    if(!window_) window_=SDL_CreateWindow("Discovery Station",SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,ui::kLogicalWidth,ui::kLogicalHeight,SDL_WINDOW_SHOWN);
    if(!window_){std::fprintf(stderr,"Window creation failed: %s\n",SDL_GetError());shutdown();return false;}

    renderer_=SDL_CreateRenderer(window_,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer_) renderer_=SDL_CreateRenderer(window_,-1,SDL_RENDERER_ACCELERATED);
    if(!renderer_) renderer_=SDL_CreateRenderer(window_,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer_){std::fprintf(stderr,"Renderer creation failed: %s\n",SDL_GetError());shutdown();return false;}

    SDL_RenderSetLogicalSize(renderer_,ui::kLogicalWidth,ui::kLogicalHeight);
    SDL_RenderSetIntegerScale(renderer_,SDL_TRUE);
    open_controllers();
    load_profile();
    load_local_library();
    rebuild_recommendations();
    refresh_visible_media();
    running_=true;
    return true;
}

void App::open_controllers(){
    if(controller_||joystick_) return;
    const int count=SDL_NumJoysticks();
    for(int i=0;i<count;++i){
        if(SDL_IsGameController(i)){
            controller_=SDL_GameControllerOpen(i);
            if(controller_){
                const char* name=SDL_GameControllerName(controller_);
                std::fprintf(stderr,"Discovery Station: controller opened: %s\n",
                             name?name:"unknown");
                return;
            }
        }
    }
    // Fallback for KNULLI input devices which SDL exposes as raw joysticks.
    if(count>0){
        joystick_=SDL_JoystickOpen(0);
        if(joystick_){
            joystick_instance_id_=SDL_JoystickInstanceID(joystick_);
            const char* name=SDL_JoystickName(joystick_);
            std::fprintf(stderr,"Discovery Station: raw joystick opened: %s\n",
                         name?name:"unknown");
        }
    }
}

std::size_t App::browse_first_visible() const{
    return selected_browse_>4?selected_browse_-4:0;
}
std::size_t App::recommendation_first_visible() const{
    return selected_recommendation_>1?selected_recommendation_-1:0;
}

void App::load_local_library(){
    games_=load_local_games(roms_root_,library_diagnostic_);
    browse_indices_.resize(games_.size());
    std::iota(browse_indices_.begin(),browse_indices_.end(),0);
    std::sort(browse_indices_.begin(),browse_indices_.end(),[this](std::size_t a,std::size_t b){
        const std::string an=lower_copy(games_[a].name);
        const std::string bn=lower_copy(games_[b].name);
        if(an!=bn) return an<bn;
        return games_[a].system<games_[b].system;
    });
    std::fprintf(stderr,"Discovery Station: %s (%s)\n",
                 library_diagnostic_.c_str(),roms_root_.c_str());
}

void App::rebuild_recommendations(){
    recommendations_=build_recommendations(games_,feedback_,taste_weights_);
    if(recommendations_.empty()) selected_recommendation_=0;
    else if(selected_recommendation_>=recommendations_.size())
        selected_recommendation_=recommendations_.size()-1;
}

void App::refresh_visible_media(){
    if(!renderer_) return;
    for(std::size_t slot=0;slot<visible_images_.size();++slot){
        std::size_t game_index=games_.size();
        if(selected_tab_==0){
            if(discover_view_==0){
                const std::size_t pos=recommendation_first_visible()+slot;
                if(pos<recommendations_.size()) game_index=recommendations_[pos].game_index;
            }else if(browse_expanded_){
                const std::size_t pos=(selected_browse_>1?selected_browse_-1:0)+slot;
                if(pos<browse_indices_.size()) game_index=browse_indices_[pos];
            }else if(slot==0 && selected_browse_<browse_indices_.size()){
                game_index=browse_indices_[selected_browse_];
            }
        }

        std::string path;
        if(game_index<games_.size()){
            const auto& game=games_[game_index];
            path=!game.image_path.empty()?game.image_path:game.thumbnail_path;
        }
        if(path!=visible_image_paths_[slot]){
            if(visible_images_[slot]) SDL_DestroyTexture(visible_images_[slot]);
            visible_images_[slot]=nullptr;
            visible_image_paths_[slot]=path;
            if(!path.empty()){
                visible_images_[slot]=load_image_texture(renderer_,path);
                const auto& game=games_[game_index];
                if(!visible_images_[slot] && !game.thumbnail_path.empty() &&
                   game.thumbnail_path!=path){
                    visible_images_[slot]=load_image_texture(renderer_,game.thumbnail_path);
                    visible_image_paths_[slot]=game.thumbnail_path;
                }
            }
        }
    }
}

void App::run(){
    render();
    while(running_){
        SDL_Event event;
        if(SDL_WaitEventTimeout(&event,250)!=0){
            handle_event(event);
            while(SDL_PollEvent(&event)) handle_event(event);
        }
        if(running_) render();
    }
}

void App::switch_tab(){
    selected_tab_=1-selected_tab_;
    refresh_visible_media();
}
void App::switch_discover_view(){
    discover_view_=1-discover_view_;
    browse_expanded_=false;
    refresh_visible_media();
}
void App::handle_confirm(){
    if(selected_tab_==1){
        taste_weights_[static_cast<std::size_t>(selected_taste_)]=50;
        rebuild_recommendations();
        save_profile();
        return;
    }
    if(discover_view_==1 && !browse_expanded_){
        if(!browse_indices_.empty()) browse_expanded_=true;
        refresh_visible_media();
        return;
    }
    apply_feedback(1);
}
void App::handle_back(){
    if(selected_tab_==1){
        selected_tab_=0;
        refresh_visible_media();
        return;
    }
    if(discover_view_==1){
        if(browse_expanded_) browse_expanded_=false;
        else discover_view_=0;
        refresh_visible_media();
        return;
    }
    // In For You, A is the Disliked signal. The same key acts as Back in
    // the nested Browse view and on the My Taste page.
    apply_feedback(5);
}
void App::apply_feedback(int value){
    if(selected_tab_!=0) return;
    std::size_t index=games_.size();
    if(discover_view_==0){
        if(selected_recommendation_<recommendations_.size())
            index=recommendations_[selected_recommendation_].game_index;
    }else if(selected_browse_<browse_indices_.size()){
        index=browse_indices_[selected_browse_];
    }
    if(index>=games_.size()) return;
    feedback_[local_game_key(games_[index])]=value;
    save_profile();
    rebuild_recommendations();
    refresh_visible_media();
}

void App::handle_direction(int dx,int dy){
    if(selected_tab_==1){
        if(dy<0){
            if(selected_taste_==0){selected_tab_=0;refresh_visible_media();}
            else --selected_taste_;
        }else if(dy>0) selected_taste_=std::min(4,selected_taste_+1);
        if(dx){
            auto& weight=taste_weights_[static_cast<std::size_t>(selected_taste_)];
            weight=std::clamp(weight+dx*5,0,100);
            rebuild_recommendations();
            save_profile();
        }
        return;
    }

    if(discover_view_==0){
        if(dy<0){selected_tab_=1;selected_taste_=0;refresh_visible_media();return;}
        if(dx && !recommendations_.empty()){
            const int next=static_cast<int>(selected_recommendation_)+dx;
            selected_recommendation_=static_cast<std::size_t>(
                std::clamp(next,0,static_cast<int>(recommendations_.size())-1));
            refresh_visible_media();
        }
    }else if(browse_expanded_){
        if(dy<0){browse_expanded_=false;refresh_visible_media();return;}
        if(dx && !browse_indices_.empty()){
            const int next=static_cast<int>(selected_browse_)+dx;
            selected_browse_=static_cast<std::size_t>(
                std::clamp(next,0,static_cast<int>(browse_indices_.size())-1));
            refresh_visible_media();
        }
    }else{
        if(dy<0){
            if(selected_browse_==0){selected_tab_=1;selected_taste_=0;}
            else --selected_browse_;
            refresh_visible_media();
        }else if(dy>0 && !browse_indices_.empty()){
            selected_browse_=std::min(browse_indices_.size()-1,selected_browse_+1);
            refresh_visible_media();
        }
    }
}

void App::handle_event(const SDL_Event& e){
    if(e.type==SDL_QUIT){running_=false;return;}
    if(e.type==SDL_KEYDOWN&&!e.key.repeat){
        switch(e.key.keysym.sym){
        case SDLK_ESCAPE:case SDLK_q:running_=false;break;
        case SDLK_LEFT:handle_direction(-1,0);break;
        case SDLK_RIGHT:handle_direction(1,0);break;
        case SDLK_UP:handle_direction(0,-1);break;
        case SDLK_DOWN:handle_direction(0,1);break;
        case SDLK_TAB:if(selected_tab_==0)switch_discover_view();else switch_tab();break;
        case SDLK_RETURN:case SDLK_SPACE:handle_confirm();break;
        case SDLK_BACKSPACE:handle_back();break;
        case SDLK_m:apply_feedback(2);break;
        case SDLK_p:apply_feedback(3);break;
        case SDLK_e:apply_feedback(4);break;
        case SDLK_d:apply_feedback(5);break;
        default:break;
        }
        return;
    }

    if(e.type==SDL_CONTROLLERDEVICEADDED||e.type==SDL_JOYDEVICEADDED){open_controllers();return;}
    if(e.type==SDL_CONTROLLERDEVICEREMOVED){
        if(controller_&&SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller_))==e.cdevice.which){
            SDL_GameControllerClose(controller_);controller_=nullptr;
        }
        open_controllers();return;
    }
    if(e.type==SDL_JOYDEVICEREMOVED){
        if(joystick_&&joystick_instance_id_==e.jdevice.which){
            SDL_JoystickClose(joystick_);joystick_=nullptr;joystick_instance_id_=-1;
        }
        open_controllers();return;
    }

    if(e.type==SDL_CONTROLLERBUTTONDOWN){
        switch(e.cbutton.button){
        case SDL_CONTROLLER_BUTTON_DPAD_UP:handle_direction(0,-1);break;
        case SDL_CONTROLLER_BUTTON_DPAD_DOWN:handle_direction(0,1);break;
        case SDL_CONTROLLER_BUTTON_DPAD_LEFT:handle_direction(-1,0);break;
        case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:handle_direction(1,0);break;

        // RG35XX H/KNULLI reports the physical face buttons with A/B and X/Y
        // labels reversed in SDL. These handlers intentionally swap those
        // event names to match the physical labels printed on the shell.
        case SDL_CONTROLLER_BUTTON_A:handle_confirm();break; // physical B
        case SDL_CONTROLLER_BUTTON_B:handle_back();break;    // physical A
        case SDL_CONTROLLER_BUTTON_Y:apply_feedback(2);break; // physical X -> Maybe
        case SDL_CONTROLLER_BUTTON_X:apply_feedback(3);break; // physical Y -> Played

        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:selected_tab_=1;refresh_visible_media();break;
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:selected_tab_=0;refresh_visible_media();break;
        case SDL_CONTROLLER_BUTTON_START:
            if(selected_tab_==0)switch_discover_view();else switch_tab();
            break;
        case SDL_CONTROLLER_BUTTON_BACK:running_=false;break;
        default:break;
        }
        return;
    }

    if(e.type==SDL_CONTROLLERAXISMOTION){
        const Uint32 now=SDL_GetTicks();
        if(e.caxis.axis==SDL_CONTROLLER_AXIS_TRIGGERLEFT && e.caxis.value>kAxisDeadZone &&
           now-last_trigger_feedback_ms_>kTriggerRepeatMs){
            apply_feedback(4);last_trigger_feedback_ms_=now;return;
        }
        if(e.caxis.axis==SDL_CONTROLLER_AXIS_TRIGGERRIGHT && e.caxis.value>kAxisDeadZone &&
           now-last_trigger_feedback_ms_>kTriggerRepeatMs){
            apply_feedback(5);last_trigger_feedback_ms_=now;return;
        }
        if(now-last_axis_move_ms_>=kAxisRepeatMs){
            if(e.caxis.axis==SDL_CONTROLLER_AXIS_LEFTX){
                if(e.caxis.value<=-kAxisDeadZone){handle_direction(-1,0);last_axis_move_ms_=now;}
                else if(e.caxis.value>=kAxisDeadZone){handle_direction(1,0);last_axis_move_ms_=now;}
            }else if(e.caxis.axis==SDL_CONTROLLER_AXIS_LEFTY){
                if(e.caxis.value<=-kAxisDeadZone){handle_direction(0,-1);last_axis_move_ms_=now;}
                else if(e.caxis.value>=kAxisDeadZone){handle_direction(0,1);last_axis_move_ms_=now;}
            }
        }
        return;
    }

    if(e.type==SDL_JOYHATMOTION&&!controller_&&joystick_&&e.jhat.which==joystick_instance_id_){
        if(e.jhat.value&SDL_HAT_UP)handle_direction(0,-1);
        else if(e.jhat.value&SDL_HAT_DOWN)handle_direction(0,1);
        else if(e.jhat.value&SDL_HAT_LEFT)handle_direction(-1,0);
        else if(e.jhat.value&SDL_HAT_RIGHT)handle_direction(1,0);
        return;
    }
    if(e.type==SDL_JOYAXISMOTION&&!controller_&&joystick_&&e.jaxis.which==joystick_instance_id_){
        const Uint32 now=SDL_GetTicks();
        if(now-last_axis_move_ms_>=kAxisRepeatMs){
            if(e.jaxis.axis==0&&e.jaxis.value<=-kAxisDeadZone){handle_direction(-1,0);last_axis_move_ms_=now;}
            else if(e.jaxis.axis==0&&e.jaxis.value>=kAxisDeadZone){handle_direction(1,0);last_axis_move_ms_=now;}
            else if(e.jaxis.axis==1&&e.jaxis.value<=-kAxisDeadZone){handle_direction(0,-1);last_axis_move_ms_=now;}
            else if(e.jaxis.axis==1&&e.jaxis.value>=kAxisDeadZone){handle_direction(0,1);last_axis_move_ms_=now;}
        }
        return;
    }
    if(e.type==SDL_JOYBUTTONDOWN&&!controller_&&joystick_&&e.jbutton.which==joystick_instance_id_){
        // The RG35XX H raw SDL button indices are reversed for both face-button pairs
        // relative to their printed labels, matching the mapping seen via GameController.
        switch(e.jbutton.button){
        case 0:handle_back();break;       // physical A
        case 1:handle_confirm();break;    // physical B
        case 2:apply_feedback(3);break;   // physical Y -> Played
        case 3:apply_feedback(2);break;   // physical X -> Maybe
        case 6:if(selected_tab_==0)switch_discover_view();else switch_tab();break;
        case 7:running_=false;break;
        default:break;
        }
    }
}

void App::load_profile(){
    char* base=SDL_GetPrefPath("OpenAI","DiscoveryStation");
    if(!base)return;
    const std::string path=std::string(base)+"profile.ini";SDL_free(base);
    std::ifstream input(path);if(!input)return;
    std::string line;
    while(std::getline(input,line)){
        if(line.rfind("feedback=",0)==0){
            const std::string payload=line.substr(9);
            const auto sep=payload.find('|');if(sep==std::string::npos)continue;
            try{feedback_[payload.substr(sep+1)]=std::clamp(std::stoi(payload.substr(0,sep)),0,5);}catch(...){}
        }else if(line.rfind("taste=",0)==0){
            std::istringstream stream(line.substr(6));std::string token;
            for(int& value:taste_weights_){
                if(!std::getline(stream,token,','))break;
                try{value=std::clamp(std::stoi(token),0,100);}catch(...){}
            }
        }
    }
}
void App::save_profile(){
    char* base=SDL_GetPrefPath("OpenAI","DiscoveryStation");
    if(!base)return;
    const std::string path=std::string(base)+"profile.ini";SDL_free(base);
    std::ofstream output(path,std::ios::trunc);if(!output)return;
    for(const auto& item:feedback_)output<<"feedback="<<item.second<<"|"<<item.first<<"\n";
    output<<"taste="<<taste_weights_[0]<<","<<taste_weights_[1]<<","<<taste_weights_[2]<<","
          <<taste_weights_[3]<<","<<taste_weights_[4]<<"\n";
}

void App::render(){
    SDL_SetRenderDrawColor(renderer_,5,5,12,255);SDL_RenderClear(renderer_);
    if(selected_tab_==1){
        ui::draw_my_taste(renderer_,selected_taste_,taste_weights_);
    }else if(discover_view_==0){
        ui::draw_recommendations(renderer_,games_,recommendations_,selected_recommendation_,
                                 visible_images_,feedback_);
    }else if(browse_expanded_){
        ui::draw_browse_expanded(renderer_,games_,browse_indices_,selected_browse_,
                                 visible_images_,feedback_);
    }else{
        ui::draw_browse_list(renderer_,games_,browse_indices_,selected_browse_,
                             browse_first_visible(),visible_images_[0]);
    }
    SDL_RenderPresent(renderer_);
}

void App::shutdown(){
    save_profile();
    for(auto*& image:visible_images_){if(image)SDL_DestroyTexture(image);image=nullptr;}
    if(controller_){SDL_GameControllerClose(controller_);controller_=nullptr;}
    if(joystick_){SDL_JoystickClose(joystick_);joystick_=nullptr;}
    if(renderer_){SDL_DestroyRenderer(renderer_);renderer_=nullptr;}
    if(window_){SDL_DestroyWindow(window_);window_=nullptr;}
    SDL_Quit();
}
} // namespace discovery_station
