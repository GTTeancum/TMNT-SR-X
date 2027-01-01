// The arcade's scenes without players, before a stage or after the last: arcade/Stage_NN.flm (scenes.py), every pixel as
// the arcade has it. A frame is what changed since the one before, in 256 colours that may change too.
#include "arcade.h"

#include <3ds.h>
#include <citro2d.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "data.h"
#ifdef ARCADE_TEST
unsigned long DbgPrint(const char* format, ...);
#define printf DbgPrint
#endif

#define FILM_MAGIC   0x4D4C4654u // "TFLM"
#define FILM_VERSION 2
#define TEX_W        512
#define TEX_H        256
#define SCREEN_W     400
#define SCREEN_H     240
#define FADE         0.3f
#define FRAME_TIME   (1.0f / 60.0f)
typedef struct {
	uint32_t magic;
	uint16_t version, width, height, fps;
	uint32_t frameCount;
	char     bank[16];       // its sounds'
} FilmHeader;              // then each frame: how many events (u32) and those, by how many pixels some have moved
                           // (i32), its bytes (u32), then its runs: pixels to pass over (u16), pixels (u16), their colours
#define RUN_SAME  0x8000   // (one colour for all of them)
#define RUN_MOVED 0x4000   // (none: they're as those that many pixels on were)
_Static_assert(sizeof(FilmHeader) == 32, "FilmHeader layout");
typedef struct {
	uint8_t  kind, hero;     // (hero: only if he's the best player; ANYONE)
	uint16_t bytes;          // of what follows
} FilmEvent;
enum { FILM_COLOURS = 1 /* each its number and its RGB565 (u16s) */, FILM_MUSIC, FILM_SOUND /* their names */, ANYONE = 0xFF };

// What comes with a frame; false if the file's damaged
static bool events(const uint8_t* blob, size_t size, size_t* at, int hero, uint16_t* palette)
{
	uint32_t count;
	if (size - *at < 4)
		return false;
	memcpy(&count, blob + *at, 4);
	*at += 4;
	while (count--) {
		FilmEvent e;
		if (size - *at < sizeof(e))
			return false;
		memcpy(&e, blob + *at, sizeof(e));
		*at += sizeof(e);
		if (e.bytes > size - *at)
			return false;
		const uint8_t* data = blob + *at;
		*at += e.bytes;
		if (e.hero != ANYONE && e.hero != hero)
			continue;
		if (e.kind == FILM_COLOURS) {
			for (int i = 0; i + 4 <= e.bytes; i += 4) {
				uint16_t colour[2];
				memcpy(colour, data + i, 4);
				if (colour[0] > 255)
					return false;
				palette[colour[0]] = colour[1];
			}
		} else if (!e.bytes || data[e.bytes - 1]) {
			return false;
		} else if (e.kind == FILM_MUSIC) {
			audioPlayMusic((const char*)data, NULL, false, false, 1.0f);
		} else if (e.kind == FILM_SOUND) {
			audioPlayName((const char*)data);
		}
	}
	return true;
}

// One frame's changes onto the picture; false if the file's damaged
static bool nextFrame(const uint8_t* blob, size_t size, size_t* at, uint8_t* pixels, size_t count)
{
	uint32_t bytes;
	int32_t moved;
	uint8_t* old = pixels + count; // (the picture before, when some of it moves)
	if (size - *at < 8)
		return false;
	memcpy(&moved, blob + *at, 4);
	memcpy(&bytes, blob + *at + 4, 4);
	*at += 8;
	if (moved)
		memcpy(old, pixels, count);
	if (bytes > size - *at)
		return false;
	const uint8_t *p = blob + *at, *end = p + bytes;
	*at += bytes;
	size_t to = 0;
	while (end - p >= 4) {
		uint16_t skip, run;
		memcpy(&skip, p, 2);
		memcpy(&run, p + 2, 2);
		p += 4;
		size_t n = run & 0x3FFF, own = run & RUN_SAME ? 1 : run & RUN_MOVED ? 0 : n;
		to += skip;
		if (to + n > count || own > (size_t)(end - p))
			return false;
		if (run & RUN_MOVED) {
			int64_t from = (int64_t)to + moved;
			if (!moved || from < 0 || from + (int64_t)n > (int64_t)count)
				return false;
			memcpy(pixels + to, old + from, n);
		} else if (run & RUN_SAME)
			memset(pixels + to, *p, n);
		else
			memcpy(pixels + to, p, n);
		p += own;
		to += n;
	}
	return p == end;
}

// The picture into the texture, whose 8x8 tiles' pixels are in the GPU's own order
static void toTexture(const FilmHeader* h, const uint16_t* palette, const uint8_t* pixels, C3D_Tex* tex)
{
	static const uint8_t kX[8] = { 0, 1, 4, 5, 16, 17, 20, 21 }, kY[8] = { 0, 2, 8, 10, 32, 34, 40, 42 };
	for (unsigned y = 0; y < h->height; y++) {
		uint16_t* row = (uint16_t*)tex->data + (y & ~7u) * TEX_W + kY[y & 7];
		for (unsigned x = 0; x < h->width; x++)
			row[((x & ~7u) << 3) + kX[x & 7]] = palette[*pixels++];
	}
	GSPGPU_FlushDataCache(tex->data, (size_t)h->height * TEX_W * 2);
}

static void play(C3D_RenderTarget* top, const uint8_t* blob, size_t size, const FilmHeader* h, uint8_t* pixels, C3D_Tex* tex, u32 skip)
{
	uint16_t palette[256] = { 0 };
	int hero = arcadeHero();
	const Tex3DS_SubTexture sub = { h->width, h->height, 0.0f, 1.0f, (float)h->width / TEX_W, 1.0f - (float)h->height / TEX_H };
	const C2D_Image image = { tex, &sub };
	audioInit();
	if (h->bank[0])
		audioLoadBank(h->bank);
	size_t at = sizeof(*h), count = (size_t)h->width * h->height;
	uint32_t shown = 0;
	u64 begin = osGetTime();
	float fade = -1; // (its last picture fading out, 0 to 1)
	while (aptMainLoop() && fade < 1) {
		hidScanInput();
		uint32_t due = (uint32_t)((osGetTime() - begin) * h->fps / 1000) + 1;
		bool changed = false;
		while (fade < 0 && shown < due && shown < h->frameCount) {
			if (!events(blob, size, &at, hero, palette) || !nextFrame(blob, size, &at, pixels, count)) {
				printf("film: damaged at frame %d\n", (int)shown);
				fade = 0;
			}
			shown++;
			changed = true;
		}
		if (fade >= 0) {
			fade += FRAME_TIME / FADE;
		} else if (due > h->frameCount || hidKeysDown() & skip) {
			fade = 0;
			audioStopMusic(FADE);
		}
		audioTick(FRAME_TIME);
		C3D_FrameBegin(C3D_FRAME_SYNCDRAW); // (the GPU done with the texture)
		if (changed)
			toTexture(h, palette, pixels, tex);
		C2D_TargetClear(top, C2D_Color32(0, 0, 0, 255));
		C2D_SceneBegin(top);
		C2D_DrawImageAt(image, (float)(SCREEN_W - h->width) / 2, (float)(SCREEN_H - h->height) / 2, 0.5f, NULL, 1, 1);
		if (fade > 0)
			C2D_DrawRectSolid(0, 0, 0.9f, SCREEN_W, SCREEN_H, C2D_Color32(0, 0, 0, (u8)(255.0f * (fade > 1 ? 1 : fade))));
		C3D_FrameEnd(0);
	}
	C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
	C2D_TargetClear(top, C2D_Color32(0, 0, 0, 255));
	C3D_FrameEnd(0);
	audioStopMusic(0);
}

void arcadeFilm(C3D_RenderTarget* top, int stage)
{
	char path[40];
	size_t size = 0;
	snprintf(path, sizeof(path), "arcade/Stage_%02d.flm", stage);
	uint8_t* blob = ARCADE_STAGE(stage) ? dataReadFile(path, &size) : NULL;
	if (!blob)
		return;
	const FilmHeader* h = (const FilmHeader*)blob;
	bool good = size >= sizeof(*h) && h->magic == FILM_MAGIC && h->version == FILM_VERSION && h->width && h->height && h->fps &&
	            h->width <= SCREEN_W && h->height <= SCREEN_H && h->width % 8 == 0 && h->height % 8 == 0 && !h->bank[15];
	uint8_t* pixels = good ? calloc(h->width, 2 * h->height) : NULL;
	C3D_Tex tex;
	if (pixels && C3D_TexInit(&tex, TEX_W, TEX_H, GPU_RGB565)) {
		memset(tex.data, 0, tex.size);
		printf("film: stage %d, %d frames\n", stage, (int)h->frameCount);
		// (the ending isn't lost to a button still going from the fight)
		play(top, blob, size, h, pixels, &tex, stage == ARCADE_TMNT_END || stage == ARCADE_TIME_END || stage == ARCADE_THIRD_END ? KEY_START : KEY_A | KEY_START);
		C3D_TexDelete(&tex);
	} else {
		printf("film: stage %d not shown\n", stage);
	}
	free(pixels);
	free(blob);
}
