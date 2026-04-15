#ifndef MAIN_MENU_HPP
#define MAIN_MENU_HPP

typedef struct
{
    const char *title;
    float fontSize;
    float spacing;
    Rectangle bg;
} Button;

inline Color blueSea = Color{0x00, 0x21, 0x40, 0xff};
class MainMenu
{
private:
    char gameTitle[30];
    Button Start, About, Quit;
    Font titleFont;

    // to show popup if clicked on about button
    Rectangle POPUP;
    bool showPOPUP;

public:
    MainMenu(const char *gameLabel, const char *gameTitleFontPath);
    void update();
    void draw();
    ~MainMenu();
};

#endif
