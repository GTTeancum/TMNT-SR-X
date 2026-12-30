// The arcade's scenes without players, before a stage: arcade/Stage_NN.flm (scenes.py), every pixel as the arcade has
// it. A frame is what changed since the one before, in the film's own 256 colours.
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
#define FILM_VERSION 1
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
	char     music[32];
	uint16_t palette[256]; // (RGB565)
} FilmHeader;              // then each frame: its bytes (u32), then its runs: pixels to pass over (u16), pixels (u16,
#define RUN_SAME 0x8000    // with this one colour for all of them), their colours
_Static_assert(sizeof(FilmHeader) == 560, "FilmHeader layout");

// One frame's changes onto the picture; false if the file's damaged
static bool nextFrame(const uint8_t* blob, size_t size, size_t* at, uint8_t* pixels, size_t count)
{
	uint32_t bytes;
	if (size - *at < 4)
		return false;
	memcpy(&bytes, blob + *at, 4);
	*at += 4;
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
		size_t n = run & ~RUN_SAME, own = run & RUN_SAME ? 1 : n;
		to += skip;
		if (to + n > count || own > (size_t)(end - p))
			return false;
		if (run & RUN_SAME)
			memset(pixels + to, *p, n);
		else
			memcpy(pixels + to, p, n);
		p += own;
		to += n;
	}
	return p == end;
}

// The picture into the texture, whose 8x8 tiles' pixels are in the GPU's own order
static void toTexture(const FilmHeader* h, const uint8_t* pixels, C3D_Tex* tex)
{
	static const uint8_t kX[8] = { 0, 1, 4, 5, 16, 17, 20, 21 }, kY[8] = { 0, 2, 8, 10, 32, 34, 40, 42 };
	for (unsigned y = 0; y < h->height; y++) {
		uint16_t* row = (uint16_t*)tex->data + (y & ~7u) * TEX_W + kY[y & 7];
		for (unsigned x = 0; x < h->width; x++)
			row[((x & ~7u) << 3) + kX[x & 7]] = h->palette[*pixels++];
	}
	GSPGPU_FlushDataCache(tex->data, (size_t)h->height * TEX_W * 2);
}

static void play(C3D_RenderTarget* top, const uint8_t* blob, size_t size, const FilmHeader* h, uint8_t* pixels, C3D_Tex* tex)
{
	const Tex3DS_SubTexture sub = { h->width, h->height, 0.0f, 1.0f, (float)h->width / TEX_W, 1.0f - (float)h->height / TEX_H };
	const C2D_Image image = { tex, &sub };
	audioInit();
	if (h->music[0])
		audioPlayMusic(h->music, NULL, false, false, 1.0f);
	size_t at = sizeof(*h), count = (size_t)h->width * h->height;
	uint32_t shown = 0;
	u64 begin = osGetTime();
	float fade = -1; // (its last picture fading out, 0 to 1)
	while (aptMainLoop() && fade < 1) {
		hidScanInput();
		uint32_t due = (uint32_t)((osGetTime() - begin) * h->fps / 1000) + 1;
		bool changed = false;
		while (fade < 0 && shown < due && shown < h->frameCount) {
			if (!nextFrame(blob, size, &at, pixels, count)) {
				printf("film: damaged at frame %d\n", (int)shown);
				fade = 0;
			}
			shown++;
			changed = true;
		}
		if (fade >= 0) {
			fade += FRAME_TIME / FADE;
		} else if (due > h->frameCount || hidKeysDown() & (KEY_A | KEY_START)) {
			fade = 0;
			audioStopMusic(FADE);
		}
		audioTick(FRAME_TIME);
		C3D_FrameBegin(C3D_FRAME_SYNCDRAW); // (the GPU done with the texture)
		if (changed)
			toTexture(h, pixels, tex);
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
	            h->width <= SCREEN_W && h->height <= SCREEN_H && h->width % 8 == 0 && h->height % 8 == 0 && !h->music[31];
	uint8_t* pixels = good ? calloc(h->width, h->height) : NULL;
	C3D_Tex tex;
	if (pixels && C3D_TexInit(&tex, TEX_W, TEX_H, GPU_RGB565)) {
		memset(tex.data, 0, tex.size);
		printf("film: stage %d, %d frames\n", stage, (int)h->frameCount);
		play(top, blob, size, h, pixels, &tex);
		C3D_TexDelete(&tex);
	} else {
		printf("film: stage %d not shown\n", stage);
	}
	free(pixels);
	free(blob);
}
