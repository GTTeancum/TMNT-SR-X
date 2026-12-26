/* Host typed source check, not an actual source MainMenu or audio event.
 * Argument is the exact already decoded authorized MenuSettings source. */
#include "cooked_boot_settings.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(int argc,char**argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
    uint8_t b[65536];size_t n=fread(b,1,sizeof b,f);assert(n&&feof(f)&&!ferror(f)&&!fclose(f));
    MarvelCookedBootMenuSettings s={0};
    assert(marvel_cooked_boot_menu_settings((MarvelCookedBytes){b,n},&s));
    assert(marvel_cooked_string_equals(s.press_any_button_music,"MUS/Menus/MainMenu")&&
           marvel_cooked_string_equals(s.main_menu_music,"MUS/Menus/MainMenu")&&
           marvel_cooked_string_equals(s.press_any_button_sound,"SFX/UI/PressAnyButton"));
    assert(s.press_any_button_music.size==s.main_menu_music.size&&
           !memcmp(s.press_any_button_music.data,s.main_menu_music.data,s.main_menu_music.size));
    MarvelCookedBootMenuSettings bad={0};
    assert(!marvel_cooked_boot_menu_settings((MarvelCookedBytes){b,n-1},&bad));
    puts("Original typed title/main MusicID alias and PressAnyButton SoundID PASS; truncated source rejected.");
    return 0;
}
