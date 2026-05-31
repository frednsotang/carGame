#include <exception>
#include <string>
#include <iostream>
#include<cstring>
#include<sstream>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include"inc/SDL_image.h"
#include"inc/SDL_ttf.h"
#include"inc/SDL_timer.h"
#include"inc/SDL.h"
#include"inc/SDL_messagebox.h"
#include"inc/SDL_image.h"
#include<vector>
#include<algorithm>
#include<math.h>
#include<deque>
  



class  AssetGame
{
   public  :
          SDL_Rect  window_rect  =  {SDL_WINDOWPOS_CENTERED ,SDL_WINDOWPOS_CENTERED , 1000,550};
          SDL_Rect  background_rect = {0,0,window_rect.w,window_rect.h};
           const char * bg_arr_game[3] =
           {
              "./ressource/Asset/background/Bgracing.JPG",
              "./ressource/Asset/background/bgracing3.JPG",
              "./ressource/Asset/background/bgd.PNG",
           };
           const char *path_icon_game  =  "./ressource/Asset/cars/car.PNG";
           unsigned  int  carsW = 50;
           unsigned  int carsH =  50;
           unsigned  int posXDefault  = window_rect.x  /  2;
            const  char *cars_game_path[10] =
            {
            "./ressource/Asset/cars/blackCarSmall.PNG",
            "./ressource/Asset/cars/blueCarSmall.PNG",
            "./ressource/Asset/cars/enemy1.PNG",
            "./ressource/Asset/cars/enemy2.PNG",
            "./ressource/Asset/cars/enemy3.PNG",
            "./ressource/Asset/cars/greenCarSmall.PNG",
            "./ressource/Asset/cars/greyCarSmall.PNG",
            "./ressource/Asset/cars/redCarSmall.PNG",
            "./ressource/Asset/cars/whiteCarSmall.PNG",
             "./ressource/Asset/cars/car.PNG",
            };
     public :
        struct OptionAsset
        {
           const char *path_arrowL =  "./ressource/Asset/optionAsset/arrow-left.PNG";
           const char *path_arrowR =  "./ressource/Asset/optionAsset/arrow-right.PNG";
           const char *path_btn_off[2]=
           {
              "./ressource/Asset/optionAsset/button_off_off.PNG",
               "./ressource/Asset/optionAsset/button_off_on.PNG"
           };
           int taille_btn_off =  2;
           int indexCompte_btn_off = 0;
           const char *path_btn_on[2] =
           {
             "./ressource/Asset/optionAsset/button_on_off.PNG",
            "./ressource/Asset/optionAsset/button_on_on.PNG"
           };
           int taille_btn_on  =  2;
           int indexCompte_btn_on = 0;
           const char *path_btn_ok =  "./ressource/Asset/optionAsset/button_ok.PNG";
        };
         Uint32   delay_time =  45;
           Uint32   Fps =  60;
           const  char *title_name ="CAR GAME";
           std::vector<SDL_Rect>bg_r;
           std::vector<SDL_Rect>menu_r;
            enum  StateGame
     {
       MENU,
       OPTION,
       PLAY,
       PAUSE,
       END
     };

};
class   Game
{
  public  :
    Game();
    ~Game();
  public  :
     void HandleInput();
     void clearRenderer();
     void refreshWind();
     void DestroyAll();
  public  :
     SDL_Window  *fenetre =  nullptr;
     SDL_Renderer  *rendu  = nullptr;
     SDL_Surface  *icon_surf = nullptr;
     SDL_Color clr_fenetre = { 255,255,255,255};
     SDL_Event  evt;
     bool running =  true;
     int state =  0;
};

Game::Game()
{
   AssetGame  asset;
   SDL_Init(SDL_INIT_EVERYTHING);
   IMG_Init(IMG_INIT_PNG |  IMG_INIT_JPG);
   TTF_Init();
    this->fenetre =  SDL_CreateWindow(asset.title_name,asset.window_rect.x,asset.window_rect.y,asset.window_rect.w,asset.window_rect.h,0);
    this->rendu =  SDL_CreateRenderer(fenetre,-1,0);

    if(this->fenetre  ==  nullptr)
        {
          SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",SDL_GetError());
        }else   std::cout<< "Ma jolie  fenetre a ete cree  !"<<std::endl;
    if(this->rendu ==  nullptr)
        {
         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",SDL_GetError());
      }else  std::cout<< "mon rendu  a ete Mis en place"<<std::endl;


      this->icon_surf  = IMG_Load(asset.path_icon_game);
       if(icon_surf ==  nullptr)
        {
          SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",IMG_GetError());
        }else { SDL_SetWindowIcon(this->fenetre,icon_surf);}
       this->state  = asset.MENU;
       SDL_FreeSurface(this->icon_surf);

}
Game::~Game()
{
  TTF_Init();
  IMG_Quit();
  SDL_Quit();
}
void Game::HandleInput()
{
     SDL_PollEvent(&this->evt);

       if(this->evt.type  ==  SDL_QUIT)  this->running = false;
       if(this->evt.type  ==  SDL_KEYDOWN)
        {
            switch(this->evt.key.keysym.sym)
            {
          case  SDLK_d:
              this->running =  false;
          break;
            }
        }

}
void Game::clearRenderer()
{
  SDL_SetRenderDrawColor(this->rendu,this->clr_fenetre.r ,this->clr_fenetre.g,this->clr_fenetre.b ,this->clr_fenetre.a);
  SDL_RenderClear(this->rendu);
}
void Game::refreshWind()
{
AssetGame  asset;
SDL_RenderPresent(this->rendu);
SDL_Delay(asset.delay_time);
}
void  Game::DestroyAll()
{

SDL_DestroyRenderer(this->rendu);
SDL_DestroyWindow(this->fenetre);
}

class  Background_Game
{
  public  :
       std::vector<SDL_Surface *>surf_bg_r =  {nullptr,nullptr,nullptr};
       std::vector<SDL_Texture *>text_bg_r =  {nullptr ,nullptr,nullptr};
       SDL_Renderer  *rendu =  nullptr;
       SDL_Rect bg_rect;
       int index_count = 0;


  public  :
    Background_Game(SDL_Renderer  *r);
    ~Background_Game();
  public:
  void setBackgroundMenu();
  void setBackgroundEnd();
  void setBackgroundOptions();
  void  DestroyAll();
};

Background_Game::Background_Game(SDL_Renderer  *r)
{
   this->rendu = r;
   AssetGame  asset;
  IMG_Init(IMG_INIT_JPG|IMG_INIT_PNG);
  std::for_each(surf_bg_r.begin() , surf_bg_r.end(),[&](auto &surf)
                {
                   surf =  IMG_Load(asset.bg_arr_game[this->index_count]);
                   this->text_bg_r[this->index_count] = SDL_CreateTextureFromSurface(this->rendu,surf);
                   this->index_count++;
                });
                    bg_rect.x =  0;
                    bg_rect.y = 0;
                    bg_rect.w = asset.window_rect.w;
                    bg_rect.h =  asset.window_rect.h;
                    asset.bg_r.push_back(bg_rect);
                    this->text_bg_r[0] = SDL_CreateTextureFromSurface(this->rendu,this->surf_bg_r[0]);
                    this->text_bg_r[1] = SDL_CreateTextureFromSurface(this->rendu,this->surf_bg_r[1]);
                    this->text_bg_r[2] = SDL_CreateTextureFromSurface(this->rendu,this->surf_bg_r[2]);

                    if(this->text_bg_r[0] ==  nullptr  ||  this->text_bg_r[1] == nullptr  || this->text_bg_r[2] ==  nullptr)
                        {
                             SDL_LogError(SDL_LOG_CATEGORY_APPLICATION," probleme au niveau %s",IMG_GetError());
                        }else {
                             std::cout<< "Woauh  Mes  background ont  ete defini"<<std::endl;
                             SDL_FreeSurface(this->surf_bg_r[0]);
                             SDL_FreeSurface(this->surf_bg_r[1]);
                             SDL_FreeSurface(this->surf_bg_r[2]);
                             }
}
Background_Game::~Background_Game()
{
  IMG_Quit();
}
void Background_Game::setBackgroundMenu()
{
    AssetGame  asset;
  SDL_SetRenderTarget(this->rendu,this->text_bg_r[0]);
  SDL_RenderCopy(this->rendu,this->text_bg_r[0],nullptr,&asset.bg_r[0]);
}
void Background_Game::setBackgroundOptions()
{
   /*  AssetGame  asset;
  SDL_SetRenderTarget(this->rendu,this->text_bg_r[1]);
  SDL_RenderCopy(this->rendu,this->text_bg_r[1],nullptr,&asset.bg_r[1]);*/

}
void Background_Game::setBackgroundEnd()
{
  /*AssetGame  asset;
  SDL_SetRenderTarget(this->rendu,this->text_bg_r[2]);
  SDL_RenderCopy(this->rendu,this->text_bg_r[2],nullptr,&asset.bg_r[2]);*/
}
void Background_Game::DestroyAll()
{
   std::for_each(this->text_bg_r.begin(),this->text_bg_r.end(),[&](auto &txt)
                 {
                      SDL_DestroyTexture(txt);
                 });
}

class  Title
{
  public  :
        SDL_Texture  *title_txt = nullptr;
        SDL_Surface  *title_surf = nullptr;
        TTF_Font  *font_game = nullptr;
        SDL_Rect title_pos =  {0,12,400,95};
        SDL_Color  clr_txt =  {0,0,3,255};
        SDL_Renderer  *rendu =  nullptr;
  public  :
      Title(SDL_Renderer  *r);
      ~Title();
  public  :
     void  setTitle();
     void Destroy();
};
Title::Title(SDL_Renderer  *r)
{
  TTF_Init();
  this->rendu =  r;
  font_game  = TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",72);
  this->title_surf =   TTF_RenderText_Solid(this->font_game,"Car Racing",this->clr_txt);
  this->title_txt = SDL_CreateTextureFromSurface(this->rendu,this->title_surf);

  if(title_surf ==  nullptr)
    {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",TTF_GetError());
    }
  if(title_txt ==  nullptr)
    {
       SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",TTF_GetError());
    }else
    {
      std::cout<< "Wouah  le titre  de mon  Jeu  est  tres  bien pensee !"<<std::endl;
      SDL_FreeSurface(title_surf);
    }

}
Title::~Title()
{
  TTF_Quit();
}
void Title::setTitle()
{

   title_pos.x = (1000/2) -  (400/2);
  SDL_SetRenderTarget(this->rendu,this->title_txt);
  SDL_RenderCopy(this->rendu,this->title_txt,nullptr,&this->title_pos);

}
void Title::Destroy()
{
  SDL_DestroyTexture(this->title_txt);
  TTF_CloseFont(this->font_game);
}

class Menu_game
{
  public  :
        ~Menu_game();
        Menu_game(SDL_Renderer  *r);
  public  :
     std::vector<SDL_Surface *>menu_surf =  {nullptr,nullptr,nullptr};
     std::vector<SDL_Texture *>menu_txt = {nullptr,nullptr,nullptr};
     std::vector<SDL_Rect>menu_rect= {{0,0,250,80},{0,0,250,80},{0,0,250,80}};
     const char *menu_option[3] =
            {
              "./ressource/Asset/menuAsset/button-options.PNG",
              "./ressource/Asset/menuAsset/button-play.PNG",
              "./ressource/Asset/menuAsset/button-quit.PNG",
            };
     int idx  =  0;
     SDL_Rect  curso_point;
     bool  clicked_btn_play =  false;
      bool  clicked_btn_options =  false;
       bool  clicked_btn_quit =  false;
     bool  hover_btn_play =  false;
      bool  hover_btn_options =  false;
       bool  hover_btn_quit =  false;
       SDL_Color  clr_txt =  {255,255,255,128};

  public :
    void SetMenu_game(SDL_Renderer  *r);
    void DestroyAll();
    void buttonClicked(SDL_Event evt);
};

Menu_game::Menu_game(SDL_Renderer  *r)
{
   IMG_Init(IMG_INIT_JPG |  IMG_INIT_PNG);
   std::for_each(this->menu_surf.begin(), this->menu_surf.end() , [&](auto &m_s)
                 {
                     switch(this->idx)
                 {
               case 0  :
                 m_s =  IMG_Load(menu_option[0]);
               break;
               case 1 :
                 m_s =  IMG_Load(menu_option[1]);
               break;
               case 2 :
                 m_s =  IMG_Load(menu_option[2]);
               break;
                 }
                    menu_rect[this->idx].x  = (1000/2) - (250/2);
                    menu_rect[this->idx].y =  this->idx * (menu_rect[this->idx].h * 2)+  123;
                    this->idx++;
                 });
     this->menu_txt[0] =  SDL_CreateTextureFromSurface(r,this->menu_surf[0]);
    this->menu_txt[1] =  SDL_CreateTextureFromSurface(r,this->menu_surf[1]);
      this->menu_txt[2] =  SDL_CreateTextureFromSurface(r,this->menu_surf[2]);

      if(this->menu_txt[0] ==  nullptr  ||  this->menu_txt[1] ==  nullptr  ||  this->menu_txt[2] ==  nullptr)
        {
          SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",IMG_GetError());
        }else  {
            std::cout << "Woauh  Mon  Menu  est parfait"<<std::endl;
            SDL_FreeSurface(menu_surf[0]);
             SDL_FreeSurface(menu_surf[1]);
              SDL_FreeSurface(menu_surf[2]);
         }


}
Menu_game::~Menu_game()
{
  IMG_Quit();
}
void  Menu_game::SetMenu_game(SDL_Renderer *r)
{
    //  button  options
    SDL_SetRenderTarget(r,menu_txt[0]);
    SDL_RenderCopy(r,menu_txt[0],nullptr,&menu_rect[0]);

     //  button  play
     SDL_SetRenderTarget(r,menu_txt[1]);
    SDL_RenderCopy(r,menu_txt[1],nullptr,&menu_rect[1]);

    //  button  quit
     SDL_SetRenderTarget(r,menu_txt[2]);
    SDL_RenderCopy(r,menu_txt[2],nullptr,&menu_rect[2]);



    // sect  hover

    // hover  btn_options

    if(this->hover_btn_options)
        {
            SDL_SetRenderDrawColor(r,clr_txt.r,clr_txt.g,clr_txt.b ,clr_txt.a);
            SDL_RenderDrawRect(r,&menu_rect[0]);
           SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_ADD);
        }

    //  hover btn_play

    if(this->hover_btn_play)
        {
        SDL_SetRenderDrawColor(r,clr_txt.r,clr_txt.g,clr_txt.b ,clr_txt.a);
        SDL_RenderDrawRect(r,&menu_rect[1]);
        SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_ADD);
        }

     //  hover btn_quit

        if(this->hover_btn_quit)
            {
            SDL_SetRenderDrawColor(r,clr_txt.r,clr_txt.g,clr_txt.b ,clr_txt.a);
            SDL_RenderDrawRect(r,&menu_rect[2]);
           SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_ADD);
            }


}
void Menu_game::DestroyAll()
{
  for(auto &m_texture  : menu_txt)
    {
     SDL_DestroyTexture(m_texture);
    }
}
void Menu_game::buttonClicked(SDL_Event evt)
{
  if(evt.type ==  SDL_MOUSEMOTION)
    {
    curso_point.x = evt.motion.x;
    curso_point.y  = evt.motion.y;
    curso_point.w = 32;
    curso_point.h =  32;
    if(this->hover_btn_options ==  false  &&   SDL_HasIntersection(&curso_point,&menu_rect[0]))
        {
          this->hover_btn_options = true;
        }else { this->hover_btn_options =  false; }
    if(this->hover_btn_play== false  &&  SDL_HasIntersection(&curso_point,&menu_rect[1]))
        {
          this->hover_btn_play = true;
        }else  {this->hover_btn_play =  false;}
   if(this->hover_btn_quit ==  false  &&  SDL_HasIntersection(&curso_point,&menu_rect[2]))
    {
      this->hover_btn_quit =  true;
    }else { this->hover_btn_quit =  false;}
    }else if(evt.type ==  SDL_MOUSEBUTTONDOWN)
    {
       curso_point.x =  evt.button.x;
       curso_point.y = evt.button.y;
       curso_point.w = 32;
       curso_point.h =  32;

     if(this->clicked_btn_options ==  false  &&  SDL_HasIntersection(&curso_point,&menu_rect[0]))
        {
           this->clicked_btn_options = true;

           std::cout<< " button options clicked "<<std::endl;
        }else
        {
          this->clicked_btn_options = false;
        }

     if(this->clicked_btn_play ==  false  &&  SDL_HasIntersection(&curso_point,&menu_rect[1]))
        {
          this->clicked_btn_play = true;

           std::cout<< "button play clicked "<<std::endl;
        }else
        {
          this->clicked_btn_play = false;
        }

     if(this->clicked_btn_quit ==  false  &&  SDL_HasIntersection(&curso_point,&menu_rect[2]))
        {
          this->clicked_btn_quit =  true;

           std::cout<< "button  quit  clicked "<<std::endl;
        }else
        {
          this->clicked_btn_quit = false;
        }


    }
}
class Option_game
{
  public  :
      SDL_Rect  bg_opt;
      SDL_Surface  *bg_surf_opt = nullptr;
      SDL_Texture  *bg_txt_opt =  nullptr;
      SDL_Rect  opt_bg_pos = {0,0,1000,550};
      SDL_Rect  pos_back_btn =  {12,12,20,20};
      SDL_Surface *all_asset_surf[7] = {nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};
      SDL_Texture *all_asset_txt[7] = {nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};
      bool btn_backisClicked = false;
      TTF_Font *font_opt = nullptr;
      SDL_Surface  *title_surf=  nullptr;
      SDL_Texture *title_txt =  nullptr;
      SDL_Color  clr_opt = {255,255,255,255};
      SDL_Rect   pos_opt_title =  {0,0,400,95};

  public  :
    Option_game(SDL_Renderer  *rendu);
    ~Option_game();
  public :
    void setBackgroundMenu(SDL_Renderer *r);
    void setButtonBack(SDL_Renderer  *r);
    void  setTitle_opt(SDL_Renderer  *r);
    void buttonBackClicked(SDL_Event evt);
    void  destroyRessource();
};
Option_game::Option_game(SDL_Renderer  *rendu)
{
   IMG_Init(IMG_INIT_JPG |  IMG_INIT_PNG);
   TTF_Init();
   AssetGame  asset_g;
   bg_surf_opt =  IMG_Load(asset_g.bg_arr_game[1]);
   bg_txt_opt = SDL_CreateTextureFromSurface(rendu,bg_surf_opt);

   //   arrow_left
   this->all_asset_surf[0] = IMG_Load("./ressource/Asset/optionAsset/arrow-left.PNG");
   this->all_asset_txt[0]  = SDL_CreateTextureFromSurface(rendu,this->all_asset_surf[0]);

   if(bg_txt_opt ==  nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",IMG_GetError());
    }else {std::cout<< "Woauh  Nous voila au options du jeu"<<std::endl;}

    if(this->all_asset_txt[0] ==  nullptr)
        {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",IMG_GetError());
        }else {std::cout<<  "le bouton est deja place"<<std::endl;}


   //  title_opt
     font_opt =  TTF_OpenFont("./ressource/font/fontTitle/roundFont.TTF",72);
     this->title_surf =  TTF_RenderText_Solid(font_opt,"Options",clr_opt);
     this->title_txt =  SDL_CreateTextureFromSurface(rendu,this->title_surf);

     if(this->title_txt ==  nullptr)
        {
         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",TTF_GetError());
        }else {std::cout<< "le titre options  est  magnifique"<<std::endl;}

    SDL_FreeSurface(this->title_surf);
    SDL_FreeSurface(bg_surf_opt);
    SDL_FreeSurface(this->all_asset_surf[0]);
}
Option_game::~Option_game()
{
  IMG_Quit();
  TTF_Quit();
}
void Option_game::setBackgroundMenu(SDL_Renderer  *r)
{
   SDL_SetRenderTarget(r,this->bg_txt_opt);
   SDL_RenderCopy(r,this->bg_txt_opt,nullptr,&opt_bg_pos);
}
void Option_game::destroyRessource()
{
  SDL_DestroyTexture(this->all_asset_txt[0]);
  SDL_DestroyTexture(this->bg_txt_opt);
  SDL_DestroyTexture(this->title_txt);
  TTF_CloseFont(this->font_opt);
}

void Option_game::setButtonBack(SDL_Renderer  *r)
{
 SDL_SetRenderTarget(r,this->all_asset_txt[0]);
 SDL_RenderCopy(r,this->all_asset_txt[0],nullptr,&this->pos_back_btn);
}
void  Option_game::buttonBackClicked(SDL_Event evt)
{
   SDL_Rect curs =  {0,0,34,34};
   if(evt.type ==  SDL_MOUSEBUTTONDOWN)
    {
        curs.x  = evt.button.x;
        curs.y =  evt.button.y;
       if(this->btn_backisClicked ==  false  &&  SDL_HasIntersection(&curs,&pos_back_btn))
        {
          this->btn_backisClicked =  true;
        }else  {  this->btn_backisClicked =  false;}

    }
}
void  Option_game::setTitle_opt(SDL_Renderer  *r)
{
    this->pos_opt_title.x = (1000/2)-(400/2);
    this->pos_opt_title.y =67;
    SDL_SetRenderTarget(r,this->title_txt);
    SDL_RenderCopy(r,this->title_txt,nullptr,&this->pos_opt_title);

}

class Items
{
  public :
      SDL_Surface  *items_surf[3] = {nullptr,nullptr,nullptr};
      SDL_Texture  *items_txt[3]  = {nullptr,nullptr,nullptr};
      TTF_Font *items_font  = nullptr;
      SDL_Color  clr_txt = {0,0,0,0};
      const  char *niv_txt =  "Niv.du jeu  stocke :   Level 1";
  public  :
    Items(SDL_Renderer *r);
    ~Items();
  public  :
  void setItems_game(SDL_Renderer *rendu);
  void DestroyGame();
};
Items::Items(SDL_Renderer *r)
{
 IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);
 TTF_Init();

 items_font =  TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",36);
 items_surf[0]  = TTF_RenderText_Solid(items_font,niv_txt,clr_txt);
 items_txt[0]  =   SDL_CreateTextureFromSurface(r,this->items_surf[0]);

 if(this->items_txt[0] ==  nullptr)
    {
       SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",TTF_GetError());
    }else { std::cout<< "niv  affichee"<<std::endl;}

 }
Items::~Items()
{
  IMG_Quit();
  TTF_Quit();
}
void Items::setItems_game(SDL_Renderer  *rendu)
{
  SDL_Rect niv_pos =  {(1000/2) -  (520/2),270,520,88};
  SDL_SetRenderTarget(rendu,this->items_txt[0]);
  SDL_RenderCopy(rendu,this->items_txt[0],nullptr,&niv_pos);
}
void Items::DestroyGame()
{
  for(auto &it_txt  :  items_txt)
    {
      SDL_DestroyTexture(it_txt);
    }
  TTF_CloseFont(items_font);
}

class Road
{
  public  :
      SDL_Rect  road_pos = {0,0,300,550};
      SDL_Rect  road_pos_1 = {0,550,300,550};
      SDL_Surface  *road_surf =  nullptr;
      SDL_Texture  *road_txt =  nullptr;
  public :
    Road(SDL_Renderer *rendu);
    ~Road();
  public  :
    void  SetRoad(SDL_Renderer  *r);
    void DestroyRoad();
    void move_road();
};
Road::Road(SDL_Renderer *r)
{
  IMG_Init(IMG_INIT_PNG  |  IMG_INIT_JPG);
  road_surf  =  IMG_Load("./ressource/Asset/road/road.PNG");
  road_txt  =  SDL_CreateTextureFromSurface(r,this->road_surf);

  if(this->road_txt ==  nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",IMG_GetError());
    }else  { std::cout<<"Ma route passe deja"<<std::endl; }

    SDL_FreeSurface(this->road_surf);
}
Road::~Road()
{
  IMG_Quit();
}
void Road::SetRoad(SDL_Renderer *r)
{
  this->road_pos.x =  (1000/2) -  (300/2);
  SDL_SetRenderTarget(r,this->road_txt);
  SDL_RenderCopy(r,this->road_txt,nullptr,&this->road_pos);

  this->road_pos_1.x = (1000/2) -  (300/2);
  SDL_SetRenderTarget(r,this->road_txt);
  SDL_RenderCopy(r,this->road_txt,nullptr,&this->road_pos_1);
}
void Road::DestroyRoad()
{
  SDL_DestroyTexture(this->road_txt);
}

void Road::move_road()
{
  this->road_pos.y-=2*2;
  this->road_pos_1.y-=2*2;
}

class   Player
{
   public  :
         SDL_Surface  *player_surf = nullptr;
         SDL_Texture   *player_txt  =  nullptr;
         SDL_Rect  player_rect =  {(650/2) + (300/2),0,50,50};
         const char  *player_path =  "./ressource/Asset/cars/redCarSmall.PNG";
         unsigned int veloX =  4;
   public  :
     Player(SDL_Renderer  *rendu);
     ~Player();
   public  :
     void setPlayer(SDL_Renderer  *r);
     void movePlayer(SDL_Event  evt);
     void DestroyAll();
};
Player::Player(SDL_Renderer *r)
{
   IMG_Init(IMG_INIT_PNG  |  IMG_INIT_JPG);
   player_surf =  IMG_Load(player_path);
   player_txt  =  SDL_CreateTextureFromSurface(r,player_surf);

   if(player_txt == nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",IMG_GetError());
    }else  { std::cout<<"Ma voiture est deja  sur la route"<<std::endl; }
    SDL_FreeSurface(player_surf);
}
Player::~Player()
{
  IMG_Quit();
}
void Player::setPlayer(SDL_Renderer  *r)
{
   player_rect.y = 450;
   SDL_SetRenderTarget(r,player_txt);
   SDL_RenderCopy(r,player_txt,nullptr,&this->player_rect);
}
void Player::DestroyAll()
{
 SDL_DestroyTexture(this->player_txt);
}
void Player::movePlayer(SDL_Event  evt)
{
   if(evt.type ==  SDL_KEYDOWN)
    {
      if(evt.key.keysym.sym ==  SDLK_RIGHT)
        {
           this->player_rect.x+=2* this->veloX;
        }else if(evt.key.keysym.sym ==  SDLK_LEFT)
        {
          this->player_rect.x-=2* this->veloX;
        }


    }
}

class  Enny_cars
{
  public :
       SDL_Surface *enny_surf = nullptr;
       SDL_Texture  *enny_txt =  nullptr;
       std::vector<SDL_Rect>enny_arr;
       SDL_Rect  enny_rect;
       SDL_Point  point_enny_rect;
       int  random_taille =  0;
       int frame = 27;
       const char *path_define = "";
       unsigned int veloY = 4;

  public  :
      Enny_cars();
      ~Enny_cars();
  public  :
    void SetEnnyAll(SDL_Renderer *rendu , int gfr);
    void drawEnny(SDL_Renderer *rendu);
    void  moveEnny();
    void DestroyEnny();

};
Enny_cars::Enny_cars()
{
    IMG_Init(IMG_INIT_PNG  |  IMG_INIT_JPG);

}
Enny_cars::~Enny_cars()
{
  IMG_Quit();
}
void  Enny_cars::SetEnnyAll(SDL_Renderer *rendu,int gfr)
{
 if(gfr  % frame ==  0)
    {
       random_taille  = rand() % (25+20);

       if(this->random_taille  > 45)
        {
             this->enny_rect.y  = 7;
             this->enny_rect.x  =  rand() %  (650 +  350);
             this->enny_rect.w  = 50;
             this->enny_rect.h =  50;
             this->point_enny_rect.y = 0;
             this->point_enny_rect.x =  0;
             enny_arr.push_back(enny_rect);
             this->path_define =  "./ressource/Asset/cars/enemy1.PNG";
        }else if(this->random_taille  > 25)
        {
          this->enny_rect.y  = 7;
          this->enny_rect.x  =  rand() %  (650 +  350);
          this->enny_rect.w  = 50;
          this->enny_rect.h =  50;
          this->point_enny_rect.y =  0;
          this->point_enny_rect.x =   0;
          enny_arr.push_back(enny_rect);
          this->path_define =  "./ressource/Asset/cars/enemy2.PNG";
        }else if(this->random_taille  > 15)
        {
           this->enny_rect.y  = 7;
           this->enny_rect.x  =  rand() %  (650 +  350);
           this->enny_rect.w  = 50;
           this->enny_rect.h =  50;
           this->point_enny_rect.y =  0;
            this->point_enny_rect.x =  0;
           enny_arr.push_back(enny_rect);
          this->path_define =  "./ressource/Asset/cars/enemy3.PNG";
        }

    }
     if(this->enny_arr.size()  >=  98) this->enny_arr.pop_back();

      this->enny_surf =  IMG_Load(this->path_define);
      this->enny_txt =  SDL_CreateTextureFromSurface(rendu,this->enny_surf);

      if(this->enny_txt == nullptr)
        {
          SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",IMG_GetError());
        }else {SDL_FreeSurface(this->enny_surf); }
}
void Enny_cars::moveEnny()
{
      for(auto &car  :  this->enny_arr)
        {
            if(car.x  <= 350 )
                {
                  car.x  =  car.w + 450;
                }
             if(car.x  >=  650)
                {
                    car.x  =  650 -  car.w;
                }
            car.y+=2*this->veloY;
        }

}
void Enny_cars::DestroyEnny()
{
  SDL_DestroyTexture(this->enny_txt);
}
void Enny_cars::drawEnny(SDL_Renderer *rendu)
{
    SDL_SetRenderTarget(rendu,this->enny_txt);
    for(auto &rect_en : this->enny_arr)
        {
          // printf(" x : %d\n",rect_en.y);
           //printf(" y : %d\n",rect_en.x);
          SDL_RenderCopyEx(rendu,this->enny_txt,nullptr,&rect_en,-180,&this->point_enny_rect,SDL_FLIP_NONE);
        }
}


class Score
{
  public  :
      SDL_Surface *scr_surf =  nullptr;
      SDL_Texture *src_txt =  nullptr;
      SDL_Texture  *vit_txt = nullptr;
      SDL_Surface  *vit_surf =  nullptr;
      SDL_Texture  *ins_txt = nullptr;
      SDL_Surface  *ins_surf = nullptr;
      SDL_Rect  pos_scr =  {650,12,235,109};
      SDL_Rect  pos_vit  =  {640,127,235,109};
      TTF_Font *font_scr =  TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",60);
      SDL_Color  clr_sc =  {255,255,255,255};
      std::string  sc_txt;
      std::string vit_texte;
  public  :
    Score();
    ~Score();
  public :
     void SetScoringGame(int sc ,  SDL_Renderer  *rendu);
     void SetVitesseCar(int vt , SDL_Renderer  *rendu);
     void  DestroyRessource();
};
Score::Score()
{
   TTF_Init();
}
Score::~Score()
{
  TTF_Quit();
}
void Score::SetScoringGame(int sc , SDL_Renderer  *rendu)
{
   this->sc_txt  = "Score :"+std::to_string(sc);
   scr_surf  = TTF_RenderText_Solid(font_scr,this->sc_txt.c_str(),clr_sc);
   this->src_txt =  SDL_CreateTextureFromSurface(rendu,this->scr_surf);

   if(this->src_txt == nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",TTF_GetError());
    }else {SDL_FreeSurface(this->scr_surf);}


    SDL_SetRenderTarget(rendu,this->src_txt);
    SDL_RenderCopy(rendu ,this->src_txt,nullptr,&this->pos_scr);
}
void  Score::SetVitesseCar(int vt,SDL_Renderer  *rendu)
{
this->vit_texte =  "Vit :"+std::to_string(vt) +"km/h";
this->vit_surf  = TTF_RenderText_Solid(font_scr,this->vit_texte.c_str(),clr_sc);
 this->vit_txt =  SDL_CreateTextureFromSurface(rendu,this->vit_surf);

if(this->vit_txt  ==  nullptr)
    {
     SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",TTF_GetError());
    }else  {SDL_FreeSurface(this->vit_surf);}

    SDL_SetRenderTarget(rendu,this->vit_txt);
    SDL_RenderCopy(rendu,this->vit_txt,nullptr,&this->pos_vit);
}
void Score::DestroyRessource()
{
  SDL_DestroyTexture(this->src_txt);
  SDL_DestroyTexture(this->vit_txt);
  TTF_CloseFont(this->font_scr);
}

class  Level
{
  public  :
      SDL_Surface  *level_surf = nullptr;
      SDL_Texture  *level_txt =  nullptr;
      std::string  level_texte;
      TTF_Font *font_level =  TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",60);
     SDL_Rect  pos_level =  {12,52,120,99};
  public :
     Level();
     ~Level();
  public  :
    void SetLevel(int lv  ,  SDL_Renderer *r);
    void DestroyAll();
};
Level::Level()
{
  TTF_Init();
}
Level::~Level()
{
  TTF_Quit();
}
void Level::SetLevel(int  lv , SDL_Renderer  *r)
{
    SDL_Color clr_level =  {12,32,123,255};
   this->level_texte  = "level:"+std::to_string(lv);
   this->level_surf  =  TTF_RenderText_Solid(this->font_level,this->level_texte.c_str(),clr_level);
   this->level_txt  = SDL_CreateTextureFromSurface(r,this->level_surf);

   if(this->level_txt ==  nullptr)
    {
     SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",TTF_GetError());
    }else {SDL_FreeSurface(this->level_surf);}

    SDL_SetRenderTarget(r,this->level_txt);
    SDL_RenderCopy(r,this->level_txt,nullptr,&this->pos_level);
}
void Level::DestroyAll()
{

   SDL_DestroyTexture(this->level_txt);
   TTF_CloseFont(this->font_level);

}

class Instructions
{
   public  :
        SDL_Surface  *ins_surf = nullptr;
        SDL_Texture *ins_txt =  nullptr;
        SDL_Rect  ins_pos =  {12,129,123,98};
        SDL_Color  clr_txt  = {255,255,255,212};
        TTF_Font  *font_ins =  nullptr;
        const char *instruction  = "(p):pause";
   public  :
     Instructions();
     ~Instructions();
   public :
    void setTextInstructions(SDL_Renderer  *rendu);
    void  DestroyInstructions();
};

Instructions::Instructions()
{
    TTF_Init();
    font_ins =  TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",36);
}
Instructions::~Instructions()
{
  TTF_Quit();
}
void Instructions::setTextInstructions(SDL_Renderer  *rendu)
{
   this->ins_surf =  TTF_RenderText_Solid(this->font_ins,this->instruction,this->clr_txt);
   this->ins_txt =  SDL_CreateTextureFromSurface(rendu,this->ins_surf);

   if(this->ins_txt ==  nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION ,  "erreur %s",TTF_GetError());
    }else  {SDL_FreeSurface(ins_surf);}

    SDL_SetRenderTarget(rendu,this->ins_txt);
    SDL_RenderCopy(rendu,this->ins_txt,nullptr,&this->ins_pos);
}
void Instructions::DestroyInstructions()
{
  SDL_DestroyTexture(this->ins_txt);
  TTF_CloseFont(this->font_ins);
}

class Pause_game
{
public :
  SDL_Surface  *pause_surf = nullptr;
  SDL_Texture  *pause_txt  =  nullptr;
  SDL_Surface  *resume_btn_surf = nullptr;
  SDL_Texture  *resume_btn_txt = nullptr;
  SDL_Surface  *exit_btn_surf =  nullptr;
  SDL_Texture  *exit_btn_txt =  nullptr;
  SDL_Rect    pos_pause = {0,0,450,200};
  SDL_Rect    pos_resume_btn = {0,0,120,60};
  SDL_Rect    pos_exit_btn =  {0,0,120,60};
  const char *path_box_pause_game = "./ressource/Asset/pauseAsset/paused-frame.PNG";
  const char *path_btn_resume =  "./ressource/Asset/pauseAsset/button-resume.PNG";
  const char *path_btn_exit =  "./ressource/Asset/pauseAsset/button-exit.PNG";
  bool clickedBtnResume =  false;
  bool  clickedBtnExit =  false;
  bool  PauseActived =  false;
public  :
      Pause_game(SDL_Renderer  *rendu);
      ~Pause_game();
public  :
     void  ActivedBoxPauseGame(SDL_Event evt);
     void setBox_pause_game(SDL_Renderer  *rendu);
     void define_btn_resume(SDL_Renderer  *rendu);
     void define_btn_exit(SDL_Renderer  *rendu);
     void BtnResumeClicked(SDL_Event evt);
     void BtnExitClicked(SDL_Event evt);
     void DestroyPauseGame();
};
Pause_game::Pause_game(SDL_Renderer  *rendu)
{
   IMG_Init(IMG_INIT_PNG  |  IMG_INIT_JPG);
   this->pause_surf  =  IMG_Load(this->path_box_pause_game);
   this->pause_txt = SDL_CreateTextureFromSurface(rendu,this->pause_surf);


   this->resume_btn_surf =  IMG_Load(this->path_btn_resume);
   this->resume_btn_txt =   SDL_CreateTextureFromSurface(rendu,this->resume_btn_surf);

   this->exit_btn_surf =  IMG_Load(this->path_btn_exit);
   this->exit_btn_txt =  SDL_CreateTextureFromSurface(rendu,this->exit_btn_surf);

   if(this->exit_btn_txt ==  nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION ,"erreur %s",IMG_GetError());
    }else  {std::cout<< "Mon button  exit  a ete defini  "<<std::endl;  SDL_FreeSurface(this->exit_btn_surf);}

   if(this->resume_btn_txt ==  nullptr)
    {
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION ,  "erreur  %s",IMG_GetError());
    }else {std::cout<< "Mon button resume a ete defini  "<<std::endl; SDL_FreeSurface(this->resume_btn_surf);}


   if(this->pause_txt ==  nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION ,  "erreur  %s",IMG_GetError());
    }else  { std::cout<< "Mon box  pause  game a ete defini"<<std::endl;  SDL_FreeSurface(this->pause_surf);}
}
Pause_game::~Pause_game()
{
  IMG_Quit();
}
void Pause_game::setBox_pause_game(SDL_Renderer  *rendu)
{
   pos_pause.x  =  (1000/2)  -  (450/2);
   pos_pause.y =   67;

    SDL_Color  clr_back  =  {0,0,0,255};
    SDL_SetRenderDrawColor(rendu,clr_back.r , clr_back.g , clr_back.b ,clr_back.a);

   SDL_SetRenderTarget(rendu,this->pause_txt);
   SDL_RenderCopy(rendu,this->pause_txt,nullptr,&this->pos_pause);
}
void  Pause_game::ActivedBoxPauseGame(SDL_Event  evt)
{
   if(evt.type ==  SDL_KEYDOWN)
    {
       if(evt.key.keysym.sym ==  SDLK_p)
        {
           this->PauseActived =  true;
        }

    }
}
void  Pause_game::DestroyPauseGame()
{
  SDL_DestroyTexture(this->pause_txt);
  SDL_DestroyTexture(this->resume_btn_txt);
  SDL_DestroyTexture(this->exit_btn_txt);
}
void  Pause_game::define_btn_resume(SDL_Renderer  *rendu)
{
     this->pos_resume_btn.x =   (this->pos_pause.x  + this->pos_resume_btn.w) -  10;
     this->pos_resume_btn.y = 200/2 +  (60/2) + 35;


     SDL_SetRenderTarget(rendu,this->resume_btn_txt);
     SDL_RenderCopy(rendu,this->resume_btn_txt,nullptr,&this->pos_resume_btn);
}
void Pause_game::define_btn_exit(SDL_Renderer  *rendu)
{
    this->pos_exit_btn.x  =(this->pos_pause.x +  this->pos_pause.w) -  (this->pos_exit_btn.w   + 60);
    this->pos_exit_btn.y = (200/2) +  (60 /2 ) +  35;

    SDL_SetRenderTarget(rendu,this->exit_btn_txt);
    SDL_RenderCopy(rendu,this->exit_btn_txt,nullptr,&this->pos_exit_btn);
}
void Pause_game::BtnResumeClicked(SDL_Event evt)
{
     SDL_Rect cursor_p =  {0,0,34,34};

     if(evt.type ==  SDL_MOUSEBUTTONDOWN)
        {
           cursor_p.x  =  evt.button.x;
           cursor_p.y =  evt.button.y;
          if(SDL_HasIntersection(&cursor_p,&pos_resume_btn))
            {
              this->clickedBtnResume = true;
            }
        }

}


class GameOver
{
  public :
        SDL_Surface *Background_GameOver  =  nullptr;
        SDL_Texture  *background_txt =  nullptr;
        SDL_Surface  *game_over_surf =  nullptr;
        SDL_Texture  *game_over_txt =  nullptr;
  public :
      SDL_Rect   background_pos_over  =  {0,0,1000,550};
      SDL_Rect   pos_txt_game_over =  {0,0,623,98};
      TTF_Font  *font_txt = TTF_OpenFont("./ressource/font/fontgame/Raleway-Black.TTF",60);
      const char *path_bg_over =  "./ressource/Asset/background/bgd.PNG";
      SDL_Color clr_txt =  {255,255,255,255};
  public  :
      SDL_Surface  *high_score =  nullptr;
      SDL_Texture  *high_score_txt = nullptr;
      SDL_Rect     high_score_pos =  {0,0,235,98};
      std::string  high_sc;
  public  :
       SDL_Surface *instru_back  =  nullptr;
       SDL_Texture *instru_back_txt =  nullptr;
       SDL_Rect    instru_back_rect  =  {0,0,734,123};
       bool  back_menu =  false;
  public  :
    GameOver(SDL_Renderer  *rendu);
    ~GameOver();
  public  :
      void DrawAll(SDL_Renderer  *rendu);
      void  DestroyTexture();
      void  scoreEnd(SDL_Renderer  *rendu ,  int sc);
      void  setInstructionBack(SDL_Renderer  *rendu);
      void  InputBackEvent(SDL_Event evt);
};

GameOver::GameOver(SDL_Renderer  *rendu)
{
   IMG_Init(IMG_INIT_PNG  |  IMG_INIT_JPG);
   TTF_Init();

   game_over_surf =   TTF_RenderText_Solid(font_txt,"GAME OVER",clr_txt);
   game_over_txt  =  SDL_CreateTextureFromSurface(rendu,game_over_surf);

   if(game_over_txt ==  nullptr)  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur  %s",TTF_GetError());
   else  SDL_FreeSurface(game_over_surf);

   Background_GameOver  = IMG_Load(this->path_bg_over);
   background_txt =  SDL_CreateTextureFromSurface(rendu,Background_GameOver);

   if(Background_GameOver ==  nullptr)  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",IMG_GetError());
   else  SDL_FreeSurface(Background_GameOver);

   this->instru_back =  TTF_RenderText_Solid(font_txt,"press  T to back  Menu",clr_txt);
   this->instru_back_txt =  SDL_CreateTextureFromSurface(rendu,this->instru_back);

   if(this->instru_back_txt == nullptr)  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION ,  "erreur  %s",TTF_GetError());
   else SDL_FreeSurface(this->instru_back);

}

GameOver::~GameOver()
{

    IMG_Quit();
    TTF_Quit();
}
void  GameOver::DrawAll(SDL_Renderer  *rendu)
{
   SDL_SetRenderTarget(rendu,this->background_txt);
   SDL_RenderCopy(rendu,this->background_txt,nullptr,&this->background_pos_over);


   this->pos_txt_game_over.x =  (1000/2)  - (623/2);
   this->pos_txt_game_over.y =   67;

   SDL_SetRenderTarget(rendu,this->game_over_txt);
   SDL_RenderCopy(rendu,this->game_over_txt,nullptr,&this->pos_txt_game_over);
}
void  GameOver::DestroyTexture()
{
  SDL_DestroyTexture(this->instru_back_txt);
  SDL_DestroyTexture(this->high_score_txt);
  SDL_DestroyTexture(this->game_over_txt);
  SDL_DestroyTexture(this->background_txt);
  TTF_CloseFont(this->font_txt);
}

void GameOver::setInstructionBack(SDL_Renderer  *rendu)
{

    this->instru_back_rect.x = (1000/2) -  (734/2);
    this->instru_back_rect.y =  230;
   SDL_SetRenderTarget(rendu, this->instru_back_txt);
   SDL_RenderCopy(rendu,this->instru_back_txt,nullptr,&this->instru_back_rect);

}

void GameOver::scoreEnd(SDL_Renderer  *rendu , int sc)
{
     this->high_sc =  "Score : "+std::to_string(sc);
    this->high_score =  TTF_RenderText_Solid(this->font_txt,high_sc.c_str(),this->clr_txt);
    this->high_score_txt =  SDL_CreateTextureFromSurface(rendu,this->high_score);


    if(this->high_score_txt ==  nullptr)  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur %s",TTF_GetError());
    else  SDL_FreeSurface(this->high_score);


    //  set score Final

     this->high_score_pos.x = (1000/2)  - (230/2);
     this->high_score_pos.y =  450;

    SDL_SetRenderTarget(rendu,this->high_score_txt);
    SDL_RenderCopy(rendu,this->high_score_txt,nullptr,&this->high_score_pos);

}

void GameOver::InputBackEvent(SDL_Event evt)
{
    if(evt.type ==  SDL_KEYDOWN)
        {
           if(evt.key.keysym.sym ==  SDLK_t)
            {
              this->back_menu =  true;

            }

        }


}


int main( int argc, char * argv[] )
{
    srand((unsigned)time(NULL));
    Game *game = new Game();
    Background_Game *bg =  new Background_Game(game->rendu);
    Title *t =  new Title(game->rendu);
    Menu_game *menu_g = new Menu_game(game->rendu);
    Option_game *opt_g =  new Option_game(game->rendu);
    Items  *it_game =  new Items(game->rendu);
    Road  *r = new Road(game->rendu);
    Player *ply =  new Player(game->rendu);
     Enny_cars *enny =  new Enny_cars();
     Score  *sc =  new Score();
     Level  *lv =  new Level();
      Instructions *inst =  new Instructions();
      Pause_game  *pg =  new Pause_game(game->rendu);
      GameOver    *gover =  new GameOver(game->rendu);
     AssetGame  asset;


     unsigned  int   tour = 0;
     unsigned  int   score = 0;
     unsigned  int   level  =  0;
     unsigned   int  distance  = 0;
     unsigned   int  vitesse  = 0;
     unsigned  int  highScore =  0;
     bool  tour_road_1 =   false;
     bool  tour_road_2  =   false;
     bool  engame =  false;

    int gamefr =0;
    do
    {

      //  Handle Input Game

       game->HandleInput();



       // update Gaming

       opt_g->buttonBackClicked(game->evt);
     //  pg->ActivedBoxPauseGame(game->evt);
      // pg->BtnResumeClicked(game->evt);


       if(menu_g->clicked_btn_play)
        {
           game->state = asset.PLAY;
           game->clr_fenetre.r = 123;
           game->clr_fenetre.g = 245;
           game->clr_fenetre.b = 123;
           game->clr_fenetre.a =255;
        }else if(menu_g->clicked_btn_quit)
        {
          SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,"Quittez car Racing","voulez-vous quittez  le jeu ?",game->fenetre);
          game->running =  false;
        }else if(menu_g->clicked_btn_options)
        {
          game->state = asset.OPTION;
        }

        if(opt_g->btn_backisClicked)
            {
             game->state = asset.MENU;
            }

         r->move_road();


         if(r->road_pos.y  <= -550)
            {
              r->road_pos.y  = 0;
              tour_road_1 =  true;
            }
         if(r->road_pos_1.y  <= 0)
            {
              r->road_pos_1.y =  550;
              tour_road_2 =  true;
            }

            if(tour_road_1 ==  true  && tour_road_2 ==  true)
                {
                  tour++;
                  distance+=50;
                  vitesse =  distance  / 2;
                  tour_road_1 = false;
                  tour_road_2 = false;
                  score+=1;
                }
                switch(vitesse)
                {
              case  50 :
                   level  = 2;
              break;
              case 100 :
                  level =  3;
              break;
              case  150 :
                  level   = 4;
              break;
              case 200  :
                  level   =   5;
               break;
              case  250 :
                   level  = 6;
              break;

                }

                if(level ==  2)
                    {
                      asset.delay_time = 35;
                    }else if(level ==  3)
                    {
                      asset.delay_time = 25;
                    }else if(level ==   4)
                    {
                      asset.delay_time  =  15;
                    }else if(level ==   5  ||  level ==  6)
                    {
                      asset.delay_time =  5;
                    }



         ply->movePlayer(game->evt);


         if(ply->player_rect.x  <=  350)
            {
                ply->player_rect.x  =  (650/2) + (300/2);
            }else if(ply->player_rect.x  >= 603)
            {
               ply->player_rect.x  = (650/2) + (300/2);
            }

             std::for_each(enny->enny_arr.begin() ,  enny->enny_arr.end() , [&](auto &e)
                           {
                              if(SDL_HasIntersection(&ply->player_rect ,&e))
                            {
                                engame =  true;

                             }
                           });

            gamefr++;


            enny->moveEnny();


             if(pg->PauseActived ==  true)
                {
                  game->state = asset.PAUSE;
                 // pg->PauseActived = false;
                }


             if(pg->clickedBtnResume == true)
                {
                  game->state = asset.PLAY;
                  //pg->clickedBtnResume = false;
                }

            if(engame ==  true)
                {
                    game->state = asset.END;
                    highScore = score;

                }


                gover->InputBackEvent(game->evt);


                if(gover->back_menu ==  true  && engame ==  true)
                    {

                          engame =  false;
                          game->state = asset.MENU;
                    }


       //   render clear

       game->clearRenderer();

      //  draw all  ressource game

        switch(game->state)
        {
    case 0 :
      //  menu  state
       bg->setBackgroundMenu();
       t->setTitle();
       menu_g->SetMenu_game(game->rendu);
        menu_g->buttonClicked(game->evt);
;    break;
    case  1 :
     // option state
     opt_g->setBackgroundMenu(game->rendu);
     opt_g->setButtonBack(game->rendu);
     opt_g->setTitle_opt(game->rendu);
     it_game->setItems_game(game->rendu);
    break;
    case  2:
     opt_g->setButtonBack(game->rendu);
     r->SetRoad(game->rendu);
     ply->setPlayer(game->rendu);
     enny->SetEnnyAll(game->rendu,gamefr);
     enny->drawEnny(game->rendu);
     sc->SetScoringGame(score,game->rendu);
     sc->SetVitesseCar(vitesse,game->rendu);
     lv->SetLevel(level,game->rendu);
     inst->setTextInstructions(game->rendu);
     //  play  state
    break;
    case  3 :
        pg->setBox_pause_game(game->rendu);
        pg->define_btn_resume(game->rendu);
        pg->define_btn_exit(game->rendu);
     //  pause state
    break;
    case  4 :
     // end  state

     //  set End Score

     sc->SetScoringGame(score,game->rendu);
     gover->DrawAll(game->rendu);
     gover->scoreEnd(game->rendu,highScore);
    // gover->setInstructionBack(game->rendu);


    break;
        }


       //  window  refresh

       game->refreshWind();


    }while(game->running);

     gover->DestroyTexture();
     pg->DestroyPauseGame();
     inst->DestroyInstructions();
     lv->DestroyAll();
     sc->DestroyRessource();
     enny->DestroyEnny();
     ply->DestroyAll();
     r->DestroyRoad();
     it_game->DestroyGame();
     opt_g->destroyRessource();
     menu_g->DestroyAll();
     t->Destroy();
     bg->DestroyAll();
    game->DestroyAll();

    delete  game;
    delete bg;
    delete t;
    delete menu_g;
    delete opt_g;
    delete it_game;
    delete r;
    delete ply;
    delete  enny;
    delete  sc;
    delete lv;
    delete  inst;
    delete  pg;
    delete   gover;

    return 1;
}
