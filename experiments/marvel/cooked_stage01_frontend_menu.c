#include "cooked_stage01_frontend_menu.h"
#include <math.h>
#include <string.h>
#define TAG(x) "ParisSerializer." #x "ReadWriter"
#define F(n,k) {#n,MARVEL_FRONTEND_##k,1}
#define V(n,k,c) {#n,MARVEL_FRONTEND_##k,c}
#define END {NULL,0,0}
typedef struct Field {const char *name;MarvelFrontendFieldKind kind;unsigned count;} Field;
/* Ordinary original Read methods, exact original assignment order:
 * Animated #2214, Box #2226, Button #2099, NinePatch #2250,
 * Dialog #2111, Selection #2256+GameSelection #983,
 * FloatText #2117, MenuText #2129, SubMenu #1865. */
static const Field anim[]={
 F(AnimationPath,STRING),F(AnimationTexture,ANIMATION_TEXTURE),F(LeftRight,FLAG),F(Scale,F32),
 F(ShaderPaletteIndex,I32),F(StartAnim,ANIMATION),F(StartAnimColor,RGBA),F(StartAnimFrame,I32),
 F(StartHorizontalFlipped,FLAG),END};
static const Field box[]={F(Color,RGBA),V(Dimensions,I32,4),F(OutlineColor,RGBA),END};
static const Field button[]={
 F(Action,I32),F(Alignement,I32),F(Case,I32),F(DropShadowColor,OPTIONAL_COLOR),V(DropShadowOffset,F32,2),
 F(DropShadowOutlineColor,OPTIONAL_COLOR),F(LineBreakSize,I32),F(OutlineColor,OPTIONAL_COLOR),
 F(OverrideString,STRING),F(Text,STRING),F(TextColor,OPTIONAL_COLOR),F(TextFont,FONT),F(TextGradientColor,OPTIONAL_COLOR),END};
static const Field nine[]={
 F(MarginBottom,U32),F(MarginLeft,U32),F(MarginRight,U32),F(MarginTop,U32),V(Size,I32,4),
 F(StretchMiddle,FLAG),F(TexturePath,STRING),END};
static const Field dialog[]={
 F(AutoAdvanceTimer,F32),F(AutoPadButtonLinesEnable,FLAG),F(AutoPadButtonLinesExtraOffsetY,F32),
 F(AutoPadButtonLinesExtraSizeY,F32),V(BoxSize,F32,2),F(BoxTexturePath,STRING),F(Case,I32),
 F(CenterText,FLAG),F(CenterTextVertical,FLAG),F(DropShadowColor,RGBA),V(DropShadowOffset,F32,2),
 F(FirstLineOffsetX,F32),F(IsInteractive,FLAG),V(LineOffset,F32,2),F(LoopOnLastLine,FLAG),
 F(MoreArrowPath,STRING),V(MoreArrowPos,F32,2),V(Offset,F32,2),F(OutlineColor,RGBA),
 F(OverrideString,STRING),F(ResizeParentBoxVertical,FLAG),F(Text,STRING),F(TextColor,RGBA),
 F(TextFont,FONT),V(TextOffset,F32,2),F(TextSound,SOUND),F(TextSoundEnabled,FLAG),F(TextSpeed,F32),END};
static const Field selection[]={
 F(Alignment,I32),F(AllowSelectingDisabled,FLAG),V(ArrowOffset,F32,2),F(CanSelectionLoop,FLAG),F(Case,I32),
 F(ConfirmSound,SOUND),F(CursorAnim,STRING),F(CursorAnimID,ANIMATION),F(CursorColor,RGBA),
 F(CursorDrawnOver,FLAG),F(CursorIsConfirmButton,FLAG),V(CursorOffset,F32,2),F(DropdownMode,FLAG),
 F(MaxShownItems,I32),F(MoveSound,SOUND),F(OffCursorAnim,STRING),F(OffCursorAnimID,ANIMATION),
 F(OffCursorColor,RGBA),V(OffCursorOffset,F32,2),V(Offset,F32,2),F(PlayConfirmSound,FLAG),
 F(RenderAsActiveWhenNotInFocus,FLAG),F(ScrollArrowAnimationPath,STRING),F(ScrollArrowPath,STRING),
 F(ScrollDownAnimID,ANIMATION),F(ScrollThumbPath,STRING),F(ScrollThumbVerticalSizeOffset,F32),
 F(ScrollUpAnimID,ANIMATION),F(ShowSelection,FLAG),F(UseIndividualItemAlignement,FLAG),
 F(NinePatchPaddingBottom,I32),F(NinePatchPaddingLeft,I32),F(NinePatchPaddingRight,I32),F(NinePatchPaddingTop,I32),END};
static const Field ftext[]={
 F(Case,I32),F(DropShadowColor,OPTIONAL_COLOR),V(DropShadowOffset,F32,2),F(FormatLocID,STRING),F(FormatString,STRING),
 F(OutlineColor,OPTIONAL_COLOR),F(Scale,F32),F(TextAlignement,I32),F(TextColor,OPTIONAL_COLOR),F(TextFont,FONT),
 F(TextGradientColor,OPTIONAL_COLOR),V(TextOffset,F32,2),F(Value,F32),END};
static const Field text[]={
 F(Case,I32),F(DropShadowColor,OPTIONAL_COLOR),V(DropShadowOffset,F32,2),F(KeepInSafeFrame,FLAG),
 F(LineBreakSize,I32),F(OutlineColor,OPTIONAL_COLOR),F(OverrideString,STRING),F(Scale,F32),F(Text,STRING),
 F(TextAlignement,I32),F(TextColor,OPTIONAL_COLOR),F(TextFont,FONT),F(TextGradientColor,OPTIONAL_COLOR),END};
static const Field sub[]={F(MenuPath,STRING),END}, empty[]={END};
static const struct {const char *tag;const Field *f;} types[]={
 {TAG(AnimatedObjectControl),anim},{TAG(ColoredBoxControl),box},{TAG(ButtonControl),button},
 {TAG(NinePatchControl),nine},{TAG(DialogControl),dialog},{TAG(GameSelectionMenuControl),selection},
 {TAG(FloatTextControl),ftext},{TAG(MenuTextControl),text},{TAG(SubMenuControl),sub},
 {TAG(MultiDirectionSelectionMenuControl),empty},{TAG(GroupControl),empty},{TAG(RenderStepControl),empty}};
static bool tag(MarvelCookedReader *r,const char *name)
{MarvelCookedBytes s;return marvel_cooked_string(r,&s)&&marvel_cooked_string_equals(s,name);}
static bool color(MarvelCookedReader *r,uint8_t out[4])
{MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,4,&b))return false;memcpy(out,b.data,4);return true;}
static bool value(MarvelCookedReader *r,const Field *d,MarvelFrontendField *out)
{
    MarvelFrontendField f={.name=d->name,.kind=d->kind,.count=d->count};
    switch(d->kind){
    case MARVEL_FRONTEND_I32:for(unsigned i=0;i<d->count;++i)if(!marvel_cooked_i32(r,f.value.i+i))return false;
        break;
    case MARVEL_FRONTEND_U32:{int32_t x;if(!marvel_cooked_i32(r,&x))return false;f.value.u=(uint32_t)x;break;}
    case MARVEL_FRONTEND_F32:for(unsigned i=0;i<d->count;++i)if(!marvel_cooked_f32(r,f.value.f+i)||!isfinite(f.value.f[i]))return false;
        break;
    case MARVEL_FRONTEND_FLAG:if(!marvel_cooked_flag(r,&f.value.flag))return false;
        break;
    case MARVEL_FRONTEND_RGBA:if(!color(r,f.value.color.rgba))return false;
        break;
    case MARVEL_FRONTEND_OPTIONAL_COLOR:
        if(!tag(r,TAG(OptionalColorID))||!color(r,f.value.color.rgba)||!tag(r,TAG(ColorID))||
            !marvel_cooked_string(r,&f.value.color.id))return false;
        break;
    case MARVEL_FRONTEND_FONT:if(!tag(r,TAG(FontID)))return false;goto string;
    case MARVEL_FRONTEND_SOUND:if(!tag(r,TAG(SoundID)))return false;goto string;
    case MARVEL_FRONTEND_ANIMATION:if(!tag(r,TAG(AnimationID)))return false;goto string;
    case MARVEL_FRONTEND_ANIMATION_TEXTURE:if(!tag(r,TAG(AnimationTextureID)))return false;goto string;
    case MARVEL_FRONTEND_STRING:string:if(!marvel_cooked_string(r,&f.value.text))return false;
        break;
    default:return false;
    }
    *out=f;return true;
}
static bool object(MarvelCookedReader *outer,MarvelFrontendMenu *m,size_t parent,size_t depth)
{
    if(m->count>=m->capacity||depth>32)return false;
    const size_t idx=m->count++;MarvelFrontendNode n={.parent=parent,.depth=depth};
    MarvelCookedReader r={0};int32_t len,children;
    if(!marvel_cooked_string(outer,&n.base.reader_name)||!marvel_cooked_i32(outer,&len)||len<4||
        !marvel_cooked_read_bytes(outer,(size_t)(len-4),&r.bytes)||
        !marvel_cooked_string(&r,&n.base.instance_properties)||!marvel_cooked_i32(&r,&children)||
        children<0||(size_t)children>m->capacity-m->count)return false;
    n.child_count=(size_t)children;
    const Field *fields=NULL;
    for(size_t i=0;i<sizeof types/sizeof *types;++i)if(marvel_cooked_string_equals(n.base.reader_name,types[i].tag)){fields=types[i].f;break;}
    if(!fields)return false;
    for(int32_t i=0;i<children;++i)if(!object(&r,m,idx,depth+1))return false;
    if(!marvel_cooked_guid(&r,&n.base.id)||!marvel_cooked_string(&r,&n.base.name)||
        !marvel_cooked_f32(&r,&n.base.x)||!marvel_cooked_f32(&r,&n.base.y)||!marvel_cooked_f32(&r,&n.base.z)||
        !isfinite(n.base.x)||!isfinite(n.base.y)||!isfinite(n.base.z)||!tag(&r,TAG(RenderPriorityID))||
        !marvel_cooked_string(&r,&n.base.render_priority)||!marvel_cooked_flag(&r,&n.base.starts_active))return false;
    n.first_field=m->field_count;
    for(const Field *d=fields;d->name;++d){
        if(m->field_count>=m->field_capacity||!value(&r,d,m->fields+m->field_count))return false;
        ++m->field_count;++n.field_count;
    }
    if(r.at!=r.bytes.size)return false;
    m->nodes[idx]=n;return true;
}
bool marvel_cooked_frontend_menu_read(MarvelCookedBytes key,MarvelCookedBytes b,MarvelFrontendMenu *m)
{
    if(!m||!m->nodes||!m->fields||!b.size||!b.data)return false;
    m->count=m->field_count=m->roots=0;m->source=(MarvelCookedBytes){0};m->key=(MarvelCookedBytes){0};
    if(!marvel_cooked_string_equals(key,"Menu\\Project\\CharacterSelect")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\CharacterSelectPanel")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\MainMenu")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\Cutscene")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\MissionSelect")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\MissionSelectItem")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\Popup")&&
        !marvel_cooked_string_equals(key,"Menu\\Project\\SpeechBubble"))return false;
    MarvelCookedReader r={.bytes=b};int32_t roots;
    if(!tag(&r,TAG(GameMenu))||!marvel_cooked_i32(&r,&roots)||roots<0||(size_t)roots>m->capacity)return false;
    for(int32_t i=0;i<roots;++i)if(!object(&r,m,SIZE_MAX,0))goto fail;
    if(r.at!=b.size)goto fail;
    m->source=b;m->key=key;m->roots=(size_t)roots;return true;
fail:m->count=m->field_count=0;return false;
}
const MarvelFrontendField *marvel_cooked_frontend_field(const MarvelFrontendMenu *m,size_t i,const char *s)
{
    if(!m||!m->source.data||i>=m->count||!s)return NULL;
    const MarvelFrontendNode *n=m->nodes+i;
    for(size_t k=0;k<n->field_count;++k)if(!strcmp(m->fields[n->first_field+k].name,s))return m->fields+n->first_field+k;
    return NULL;
}
size_t marvel_cooked_frontend_named_child(const MarvelFrontendMenu *m,size_t parent,const char *name)
{
    if(!m||!m->source.data||!name)return SIZE_MAX;
    size_t result=SIZE_MAX;
    for(size_t i=0;i<m->count;++i)if(m->nodes[i].parent==parent&&marvel_cooked_string_equals(m->nodes[i].base.name,name)){
        if(result!=SIZE_MAX)return SIZE_MAX;
        result=i;
    }
    return result;
}
