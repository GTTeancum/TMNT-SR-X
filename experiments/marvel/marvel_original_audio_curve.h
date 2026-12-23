#ifndef MARVEL_ORIGINAL_AUDIO_CURVE_H
#define MARVEL_ORIGINAL_AUDIO_CURVE_H
#include <stdint.h>
#include <stdbool.h>
/* Original ordinary FMOD Studio mode0 CURV point: integer source
 * timeline position, value, authored shape, raw mode. */
typedef struct {uint32_t position,mode;float value,shape;} MarvelOriginalLayerCurvePoint;
typedef struct {
    MarvelOriginalLayerCurvePoint points[2];
    float a,inv;
    bool accepted;
} MarvelOriginalAudioCurve;
/* Source-equivalent mode0 evaluator proved from actual original DLL
 * parsed CURV point construction and integer timeline interpolation.
 * Refuses other modes/polynomial branches not yet reached. No guessed
 * fade formula or generic tick interpolation. */
bool marvel_original_audio_curve_prepare(MarvelOriginalAudioCurve*,const MarvelOriginalLayerCurvePoint[2]);
bool marvel_original_audio_curve_eval(const MarvelOriginalAudioCurve*,uint32_t actual_source_position,float*);
#endif
