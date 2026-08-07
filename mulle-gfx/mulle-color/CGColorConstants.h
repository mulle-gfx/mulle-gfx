//
//  CGColorConstants.h
//  mulle-color
//
//  Copyright (c) 2023 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
#ifndef cg_color_constants_h__
#define cg_color_constants_h__

#include "include.h"

#include "CGColor.h"

//
// fuchsia/magenta and aqua/cyan have the same values, there rest are
// unique
//
// static initializers can't deal with inline calls yet (need constexpr) for that
// so define some helpfule macros
#define CGColorDataWithHexColor( hex)          \
{                                              \
   (((uint32_t) (hex) >> 24) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 16) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 8)  & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 0)  & 0xFF) / 255.0f  \
}

#define CGColorDataWithRGBA( red, green, blue, alpha)       \
   (CGColor) { .r = red, .g = green, .b = blue, .a = alpha }

#define CGColorDataWithRGBAComponents( rgba)   \
   (CGColor) { .r = (rgba)[ 0],                \
               .g = (rgba)[ 1],                \
               .b = (rgba)[ 2],                \
               .a = (rgba)[ 3]                 \
             }


// MEMO: *** this has to be kept in sync with mulle-hexcolor ***

#define CGColorDataAliceBlue            CGColorDataWithHexColor( CGHexColorAliceBlue)
#define CGColorDataAntiqueWhite         CGColorDataWithHexColor( CGHexColorAntiqueWhite)
#define CGColorDataAqua                 CGColorDataWithHexColor( CGHexColorAqua)
#define CGColorDataAquamarine           CGColorDataWithHexColor( CGHexColorAquamarine)
#define CGColorDataAzure                CGColorDataWithHexColor( CGHexColorAzure)
#define CGColorDataBeige                CGColorDataWithHexColor( CGHexColorBeige)
#define CGColorDataBisque               CGColorDataWithHexColor( CGHexColorBisque)
#define CGColorDataBlack                CGColorDataWithHexColor( CGHexColorBlack)
#define CGColorDataBlanchedAlmond       CGColorDataWithHexColor( CGHexColorBlanchedAlmond)
#define CGColorDataBlue                 CGColorDataWithHexColor( CGHexColorBlue)
#define CGColorDataBlueViolet           CGColorDataWithHexColor( CGHexColorBlueViolet)
#define CGColorDataBrown                CGColorDataWithHexColor( CGHexColorBrown)
#define CGColorDataBurlyWood            CGColorDataWithHexColor( CGHexColorBurlyWood)
#define CGColorDataCadetBlue            CGColorDataWithHexColor( CGHexColorCadetBlue)
#define CGColorDataChartreuse           CGColorDataWithHexColor( CGHexColorChartreuse)
#define CGColorDataChocolate            CGColorDataWithHexColor( CGHexColorChocolate)
#define CGColorDataCoral                CGColorDataWithHexColor( CGHexColorCoral)
#define CGColorDataCornflowerBlue       CGColorDataWithHexColor( CGHexColorCornflowerBlue)
#define CGColorDataCornsilk             CGColorDataWithHexColor( CGHexColorCornsilk)
#define CGColorDataCrimson              CGColorDataWithHexColor( CGHexColorCrimson)
#define CGColorDataCyan                 CGColorDataWithHexColor( CGHexColorCyan)
#define CGColorDataDarkBlue             CGColorDataWithHexColor( CGHexColorDarkBlue)
#define CGColorDataDarkCyan             CGColorDataWithHexColor( CGHexColorDarkCyan)
#define CGColorDataDarkGoldenrod        CGColorDataWithHexColor( CGHexColorDarkGoldenrod)
#define CGColorDataDarkGray             CGColorDataWithHexColor( CGHexColorDarkGray)
#define CGColorDataDarkGreen            CGColorDataWithHexColor( CGHexColorDarkGreen)
#define CGColorDataDarkKhaki            CGColorDataWithHexColor( CGHexColorDarkKhaki)
#define CGColorDataDarkMagenta          CGColorDataWithHexColor( CGHexColorDarkMagenta)
#define CGColorDataDarkOliveGreen       CGColorDataWithHexColor( CGHexColorDarkOliveGreen)
#define CGColorDataDarkOrange           CGColorDataWithHexColor( CGHexColorDarkOrange)
#define CGColorDataDarkOrchid           CGColorDataWithHexColor( CGHexColorDarkOrchid)
#define CGColorDataDarkRed              CGColorDataWithHexColor( CGHexColorDarkRed)
#define CGColorDataDarkSalmon           CGColorDataWithHexColor( CGHexColorDarkSalmon)
#define CGColorDataDarkSeaGreen         CGColorDataWithHexColor( CGHexColorDarkSeaGreen)
#define CGColorDataDarkSlateBlue        CGColorDataWithHexColor( CGHexColorDarkSlateBlue)
#define CGColorDataDarkSlateGray        CGColorDataWithHexColor( CGHexColorDarkSlateGray)
#define CGColorDataDarkTurquoise        CGColorDataWithHexColor( CGHexColorDarkTurquoise)
#define CGColorDataDarkViolet           CGColorDataWithHexColor( CGHexColorDarkViolet)
#define CGColorDataDeepPink             CGColorDataWithHexColor( CGHexColorDeepPink)
#define CGColorDataDeepSkyBlue          CGColorDataWithHexColor( CGHexColorDeepSkyBlue)
#define CGColorDataDimGray              CGColorDataWithHexColor( CGHexColorDimGray)
#define CGColorDataDodgerBlue           CGColorDataWithHexColor( CGHexColorDodgerBlue)
#define CGColorDataFirebrick            CGColorDataWithHexColor( CGHexColorFirebrick)
#define CGColorDataFloralWhite          CGColorDataWithHexColor( CGHexColorFloralWhite)
#define CGColorDataForestGreen          CGColorDataWithHexColor( CGHexColorForestGreen)
#define CGColorDataFuchsia              CGColorDataWithHexColor( CGHexColorFuchsia)
#define CGColorDataGainsboro            CGColorDataWithHexColor( CGHexColorGainsboro)
#define CGColorDataGhostWhite           CGColorDataWithHexColor( CGHexColorGhostWhite)
#define CGColorDataGold                 CGColorDataWithHexColor( CGHexColorGold)
#define CGColorDataGoldenrod            CGColorDataWithHexColor( CGHexColorGoldenrod)
#define CGColorDataGray                 CGColorDataWithHexColor( CGHexColorGray)
#define CGColorDataGreen                CGColorDataWithHexColor( CGHexColorGreen)
#define CGColorDataGreenYellow          CGColorDataWithHexColor( CGHexColorGreenYellow)
#define CGColorDataHoneydew             CGColorDataWithHexColor( CGHexColorHoneydew)
#define CGColorDataHotPink              CGColorDataWithHexColor( CGHexColorHotPink)
#define CGColorDataIndianRed            CGColorDataWithHexColor( CGHexColorIndianRed)
#define CGColorDataIndigo               CGColorDataWithHexColor( CGHexColorIndigo)
#define CGColorDataIvory                CGColorDataWithHexColor( CGHexColorIvory)
#define CGColorDataKhaki                CGColorDataWithHexColor( CGHexColorKhaki)
#define CGColorDataLavender             CGColorDataWithHexColor( CGHexColorLavender)
#define CGColorDataLavenderBlush        CGColorDataWithHexColor( CGHexColorLavenderBlush)
#define CGColorDataLawnGreen            CGColorDataWithHexColor( CGHexColorLawnGreen)
#define CGColorDataLemonChiffon         CGColorDataWithHexColor( CGHexColorLemonChiffon)
#define CGColorDataLightBlue            CGColorDataWithHexColor( CGHexColorLightBlue)
#define CGColorDataLightCoral           CGColorDataWithHexColor( CGHexColorLightCoral)
#define CGColorDataLightCyan            CGColorDataWithHexColor( CGHexColorLightCyan)
#define CGColorDataLightGoldenrodYellow CGColorDataWithHexColor( CGHexColorLightGoldenrodYellow)
#define CGColorDataLightGray            CGColorDataWithHexColor( CGHexColorLightGray)
#define CGColorDataLightGreen           CGColorDataWithHexColor( CGHexColorLightGreen)
#define CGColorDataLightPink            CGColorDataWithHexColor( CGHexColorLightPink)
#define CGColorDataLightSalmon          CGColorDataWithHexColor( CGHexColorLightSalmon)
#define CGColorDataLightSeaGreen        CGColorDataWithHexColor( CGHexColorLightSeaGreen)
#define CGColorDataLightSkyBlue         CGColorDataWithHexColor( CGHexColorLightSkyBlue)
#define CGColorDataLightSlateGray       CGColorDataWithHexColor( CGHexColorLightSlateGray)
#define CGColorDataLightSteelBlue       CGColorDataWithHexColor( CGHexColorLightSteelBlue)
#define CGColorDataLightYellow          CGColorDataWithHexColor( CGHexColorLightYellow)
#define CGColorDataLime                 CGColorDataWithHexColor( CGHexColorLime)
#define CGColorDataLimeGreen            CGColorDataWithHexColor( CGHexColorLimeGreen)
#define CGColorDataLinen                CGColorDataWithHexColor( CGHexColorLinen)
#define CGColorDataMagenta              CGColorDataWithHexColor( CGHexColorMagenta)
#define CGColorDataMaroon               CGColorDataWithHexColor( CGHexColorMaroon)
#define CGColorDataMediumAquamarine     CGColorDataWithHexColor( CGHexColorMediumAquamarine)
#define CGColorDataMediumBlue           CGColorDataWithHexColor( CGHexColorMediumBlue)
#define CGColorDataMediumOrchid         CGColorDataWithHexColor( CGHexColorMediumOrchid)
#define CGColorDataMediumPurple         CGColorDataWithHexColor( CGHexColorMediumPurple)
#define CGColorDataMediumSeaGreen       CGColorDataWithHexColor( CGHexColorMediumSeaGreen)
#define CGColorDataMediumSlateBlue      CGColorDataWithHexColor( CGHexColorMediumSlateBlue)
#define CGColorDataMediumSpringGreen    CGColorDataWithHexColor( CGHexColorMediumSpringGreen)
#define CGColorDataMediumTurquoise      CGColorDataWithHexColor( CGHexColorMediumTurquoise)
#define CGColorDataMediumVioletred      CGColorDataWithHexColor( CGHexColorMediumVioletRed)
#define CGColorDataMidnightBlue         CGColorDataWithHexColor( CGHexColorMidnightBlue)
#define CGColorDataMintCream            CGColorDataWithHexColor( CGHexColorMintCream)
#define CGColorDataMistyRose            CGColorDataWithHexColor( CGHexColorMistyRose)
#define CGColorDataMoccasin             CGColorDataWithHexColor( CGHexColorMoccasin)
#define CGColorDataNavajoWhite          CGColorDataWithHexColor( CGHexColorNavajoWhite)
#define CGColorDataNavy                 CGColorDataWithHexColor( CGHexColorNavy)
#define CGColorDataOldLace              CGColorDataWithHexColor( CGHexColorOldLace)
#define CGColorDataOlive                CGColorDataWithHexColor( CGHexColorOlive)
#define CGColorDataOliveDrab            CGColorDataWithHexColor( CGHexColorOliveDrab)
#define CGColorDataOrange               CGColorDataWithHexColor( CGHexColorOrange)
#define CGColorDataOrangeRed            CGColorDataWithHexColor( CGHexColorOrangeRed)
#define CGColorDataOrchid               CGColorDataWithHexColor( CGHexColorOrchid)
#define CGColorDataPaleGoldenrod        CGColorDataWithHexColor( CGHexColorPaleGoldenrod)
#define CGColorDataPaleGreen            CGColorDataWithHexColor( CGHexColorPaleGreen)
#define CGColorDataPaleTurquoise        CGColorDataWithHexColor( CGHexColorPaleTurquoise)
#define CGColorDataPaleVioletRed        CGColorDataWithHexColor( CGHexColorPaleVioletRed)
#define CGColorDataPapayaWhip           CGColorDataWithHexColor( CGHexColorPapayaWhip)
#define CGColorDataPeachPuff            CGColorDataWithHexColor( CGHexColorPeachPuff)
#define CGColorDataPeru                 CGColorDataWithHexColor( CGHexColorPeru)
#define CGColorDataPink                 CGColorDataWithHexColor( CGHexColorPink)
#define CGColorDataPlum                 CGColorDataWithHexColor( CGHexColorPlum)
#define CGColorDataPowderBlue           CGColorDataWithHexColor( CGHexColorPowderBlue)
#define CGColorDataPurple               CGColorDataWithHexColor( CGHexColorPurple)
#define CGColorDataRebeccaPurple        CGColorDataWithHexColor( CGHexColorRebeccaPurple)
#define CGColorDataRed                  CGColorDataWithHexColor( CGHexColorRed )
#define CGColorDataRosyBrown            CGColorDataWithHexColor( CGHexColorRosyBrown)
#define CGColorDataRoyalBlue            CGColorDataWithHexColor( CGHexColorRoyalBlue)
#define CGColorDataSaddleBrown          CGColorDataWithHexColor( CGHexColorSaddleBrown)
#define CGColorDataSalmon               CGColorDataWithHexColor( CGHexColorSalmon)
#define CGColorDataSandyBrown           CGColorDataWithHexColor( CGHexColorSandyBrown)
#define CGColorDataSeaGreen             CGColorDataWithHexColor( CGHexColorSeaGreen)
#define CGColorDataSeashell             CGColorDataWithHexColor( CGHexColorSeashell)
#define CGColorDataSienna               CGColorDataWithHexColor( CGHexColorSienna)
#define CGColorDataSilver               CGColorDataWithHexColor( CGHexColorSilver)
#define CGColorDataSkyBlue              CGColorDataWithHexColor( CGHexColorSkyBlue)
#define CGColorDataSlateBlue            CGColorDataWithHexColor( CGHexColorSlateBlue)
#define CGColorDataSlateGray            CGColorDataWithHexColor( CGHexColorSlateGray)
#define CGColorDataSnow                 CGColorDataWithHexColor( CGHexColorSnow)
#define CGColorDataSpringGreen          CGColorDataWithHexColor( CGHexColorSpringGreen)
#define CGColorDataSteelBlue            CGColorDataWithHexColor( CGHexColorSteelBlue)
#define CGColorDataTan                  CGColorDataWithHexColor( CGHexColorTan )
#define CGColorDataTeal                 CGColorDataWithHexColor( CGHexColorTeal)
#define CGColorDataThistle              CGColorDataWithHexColor( CGHexColorThistle)
#define CGColorDataTomato               CGColorDataWithHexColor( CGHexColorTomato)
#define CGColorDataTurquoise            CGColorDataWithHexColor( CGHexColorTurquoise)
#define CGColorDataViolet               CGColorDataWithHexColor( CGHexColorViolet)
#define CGColorDataWheat                CGColorDataWithHexColor( CGHexColorWheat)
#define CGColorDataWhite                CGColorDataWithHexColor( CGHexColorWhite)
#define CGColorDataWhiteSmoke           CGColorDataWithHexColor( CGHexColorWhiteSmoke)
#define CGColorDataYellow               CGColorDataWithHexColor( CGHexColorYellow)
#define CGColorDataYellowGreen          CGColorDataWithHexColor( CGHexColorYellowGreen)



// MEMO: use MULLE_CG_INCLUDE_BARE if you get compile errors where CGColorMakeWithHexColor
//       before including CGColor.h            


static inline CGColor   CGColorMakeAliceBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorAliceBlue)); }
static inline CGColor   CGColorMakeAntiqueWhite( void)         { return( CGColorMakeWithHexColor( CGHexColorAntiqueWhite)); }
static inline CGColor   CGColorMakeAqua( void)                 { return( CGColorMakeWithHexColor( CGHexColorAqua)); }
static inline CGColor   CGColorMakeAquamarine( void)           { return( CGColorMakeWithHexColor( CGHexColorAquamarine)); }
static inline CGColor   CGColorMakeAzure( void)                { return( CGColorMakeWithHexColor( CGHexColorAzure)); }
static inline CGColor   CGColorMakeBeige( void)                { return( CGColorMakeWithHexColor( CGHexColorBeige)); }
static inline CGColor   CGColorMakeBisque( void)               { return( CGColorMakeWithHexColor( CGHexColorBisque)); }
static inline CGColor   CGColorMakeBlack( void)                { return( CGColorMakeWithHexColor( CGHexColorBlack)); }
static inline CGColor   CGColorMakeBlanchedAlmond( void)       { return( CGColorMakeWithHexColor( CGHexColorBlanchedAlmond)); }
static inline CGColor   CGColorMakeBlue( void)                 { return( CGColorMakeWithHexColor( CGHexColorBlue)); }
static inline CGColor   CGColorMakeBlueViolet( void)           { return( CGColorMakeWithHexColor( CGHexColorBlueViolet)); }
static inline CGColor   CGColorMakeBrown( void)                { return( CGColorMakeWithHexColor( CGHexColorBrown)); }
static inline CGColor   CGColorMakeBurlyWood( void)            { return( CGColorMakeWithHexColor( CGHexColorBurlyWood)); }
static inline CGColor   CGColorMakeCadetBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorCadetBlue)); }
static inline CGColor   CGColorMakeChartreuse( void)           { return( CGColorMakeWithHexColor( CGHexColorChartreuse)); }
static inline CGColor   CGColorMakeChocolate( void)            { return( CGColorMakeWithHexColor( CGHexColorChocolate)); }
static inline CGColor   CGColorMakeCoral( void)                { return( CGColorMakeWithHexColor( CGHexColorCoral)); }
static inline CGColor   CGColorMakeCornflowerBlue( void)       { return( CGColorMakeWithHexColor( CGHexColorCornflowerBlue)); }
static inline CGColor   CGColorMakeCornsilk( void)             { return( CGColorMakeWithHexColor( CGHexColorCornsilk)); }
static inline CGColor   CGColorMakeCrimson( void)              { return( CGColorMakeWithHexColor( CGHexColorCrimson)); }
static inline CGColor   CGColorMakeCyan( void)                 { return( CGColorMakeWithHexColor( CGHexColorCyan)); }
static inline CGColor   CGColorMakeDarkBlue( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkBlue)); }
static inline CGColor   CGColorMakeDarkCyan( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkCyan)); }
static inline CGColor   CGColorMakeDarkGoldenrod( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkGoldenrod)); }
static inline CGColor   CGColorMakeDarkGray( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkGray)); }
static inline CGColor   CGColorMakeDarkGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorDarkGreen)); }
static inline CGColor   CGColorMakeDarkKhaki( void)            { return( CGColorMakeWithHexColor( CGHexColorDarkKhaki)); }
static inline CGColor   CGColorMakeDarkMagenta( void)          { return( CGColorMakeWithHexColor( CGHexColorDarkMagenta)); }
static inline CGColor   CGColorMakeDarkOliveGreen( void)       { return( CGColorMakeWithHexColor( CGHexColorDarkOliveGreen)); }
static inline CGColor   CGColorMakeDarkOrange( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkOrange)); }
static inline CGColor   CGColorMakeDarkOrchid( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkOrchid)); }
static inline CGColor   CGColorMakeDarkRed( void)              { return( CGColorMakeWithHexColor( CGHexColorDarkRed)); }
static inline CGColor   CGColorMakeDarkSalmon( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkSalmon)); }
static inline CGColor   CGColorMakeDarkSeaGreen( void)         { return( CGColorMakeWithHexColor( CGHexColorDarkSeaGreen)); }
static inline CGColor   CGColorMakeDarkSlateBlue( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkSlateBlue)); }
static inline CGColor   CGColorMakeDarkSlateGray( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkSlateGray)); }
static inline CGColor   CGColorMakeDarkTurquoise( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkTurquoise)); }
static inline CGColor   CGColorMakeDarkViolet( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkViolet)); }
static inline CGColor   CGColorMakeDeepPink( void)             { return( CGColorMakeWithHexColor( CGHexColorDeepPink)); }
static inline CGColor   CGColorMakeDeepSkyBlue( void)          { return( CGColorMakeWithHexColor( CGHexColorDeepSkyBlue)); }
static inline CGColor   CGColorMakeDimGray( void)              { return( CGColorMakeWithHexColor( CGHexColorDimGray)); }
static inline CGColor   CGColorMakeDodgerBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorDodgerBlue)); }
static inline CGColor   CGColorMakeFirebrick( void)            { return( CGColorMakeWithHexColor( CGHexColorFirebrick)); }
static inline CGColor   CGColorMakeFloralWhite( void)          { return( CGColorMakeWithHexColor( CGHexColorFloralWhite)); }
static inline CGColor   CGColorMakeForestGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorForestGreen)); }
static inline CGColor   CGColorMakeFuchsia( void)              { return( CGColorMakeWithHexColor( CGHexColorFuchsia)); }
static inline CGColor   CGColorMakeGainsboro( void)            { return( CGColorMakeWithHexColor( CGHexColorGainsboro)); }
static inline CGColor   CGColorMakeGhostWhite( void)           { return( CGColorMakeWithHexColor( CGHexColorGhostWhite)); }
static inline CGColor   CGColorMakeGold( void)                 { return( CGColorMakeWithHexColor( CGHexColorGold)); }
static inline CGColor   CGColorMakeGoldenrod( void)            { return( CGColorMakeWithHexColor( CGHexColorGoldenrod)); }
static inline CGColor   CGColorMakeGray( void)                 { return( CGColorMakeWithHexColor( CGHexColorGray)); }
static inline CGColor   CGColorMakeGreen( void)                { return( CGColorMakeWithHexColor( CGHexColorGreen)); }
static inline CGColor   CGColorMakeGreenYellow( void)          { return( CGColorMakeWithHexColor( CGHexColorGreenYellow)); }
static inline CGColor   CGColorMakeHoneydew( void)             { return( CGColorMakeWithHexColor( CGHexColorHoneydew)); }
static inline CGColor   CGColorMakeHotPink( void)              { return( CGColorMakeWithHexColor( CGHexColorHotPink)); }
static inline CGColor   CGColorMakeIndianRed( void)            { return( CGColorMakeWithHexColor( CGHexColorIndianRed)); }
static inline CGColor   CGColorMakeIndigo( void)               { return( CGColorMakeWithHexColor( CGHexColorIndigo)); }
static inline CGColor   CGColorMakeIvory( void)                { return( CGColorMakeWithHexColor( CGHexColorIvory)); }
static inline CGColor   CGColorMakeKhaki( void)                { return( CGColorMakeWithHexColor( CGHexColorKhaki)); }
static inline CGColor   CGColorMakeLavender( void)             { return( CGColorMakeWithHexColor( CGHexColorLavender)); }
static inline CGColor   CGColorMakeLavenderBlush( void)        { return( CGColorMakeWithHexColor( CGHexColorLavenderBlush)); }
static inline CGColor   CGColorMakeLawnGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorLawnGreen)); }
static inline CGColor   CGColorMakeLemonChiffon( void)         { return( CGColorMakeWithHexColor( CGHexColorLemonChiffon)); }
static inline CGColor   CGColorMakeLightBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorLightBlue)); }
static inline CGColor   CGColorMakeLightCoral( void)           { return( CGColorMakeWithHexColor( CGHexColorLightCoral)); }
static inline CGColor   CGColorMakeLightCyan( void)            { return( CGColorMakeWithHexColor( CGHexColorLightCyan)); }
static inline CGColor   CGColorMakeLightGoldenrodYellow( void) { return( CGColorMakeWithHexColor( CGHexColorLightGoldenrodYellow)); }
static inline CGColor   CGColorMakeLightGray( void)            { return( CGColorMakeWithHexColor( CGHexColorLightGray)); }
static inline CGColor   CGColorMakeLightGreen( void)           { return( CGColorMakeWithHexColor( CGHexColorLightGreen)); }
static inline CGColor   CGColorMakeLightPink( void)            { return( CGColorMakeWithHexColor( CGHexColorLightPink)); }
static inline CGColor   CGColorMakeLightSalmon( void)          { return( CGColorMakeWithHexColor( CGHexColorLightSalmon)); }
static inline CGColor   CGColorMakeLightSeaGreen( void)        { return( CGColorMakeWithHexColor( CGHexColorLightSeaGreen)); }
static inline CGColor   CGColorMakeLightSkyBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorLightSkyBlue)); }
static inline CGColor   CGColorMakeLightSlateGray( void)       { return( CGColorMakeWithHexColor( CGHexColorLightSlateGray)); }
static inline CGColor   CGColorMakeLightSteelBlue( void)       { return( CGColorMakeWithHexColor( CGHexColorLightSteelBlue)); }
static inline CGColor   CGColorMakeLightYellow( void)          { return( CGColorMakeWithHexColor( CGHexColorLightYellow)); }
static inline CGColor   CGColorMakeLime( void)                 { return( CGColorMakeWithHexColor( CGHexColorLime)); }
static inline CGColor   CGColorMakeLimeGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorLimeGreen)); }
static inline CGColor   CGColorMakeLinen( void)                { return( CGColorMakeWithHexColor( CGHexColorLinen)); }
static inline CGColor   CGColorMakeMagenta( void)              { return( CGColorMakeWithHexColor( CGHexColorMagenta)); }
static inline CGColor   CGColorMakeMaroon( void)               { return( CGColorMakeWithHexColor( CGHexColorMaroon)); }
static inline CGColor   CGColorMakeMediumAquamarine( void)     { return( CGColorMakeWithHexColor( CGHexColorMediumAquamarine)); }
static inline CGColor   CGColorMakeMediumBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorMediumBlue)); }
static inline CGColor   CGColorMakeMediumOrchid( void)         { return( CGColorMakeWithHexColor( CGHexColorMediumOrchid)); }
static inline CGColor   CGColorMakeMediumPurple( void)         { return( CGColorMakeWithHexColor( CGHexColorMediumPurple)); }
static inline CGColor   CGColorMakeMediumSeaGreen( void)       { return( CGColorMakeWithHexColor( CGHexColorMediumSeaGreen)); }
static inline CGColor   CGColorMakeMediumSlateBlue( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumSlateBlue)); }
static inline CGColor   CGColorMakeMediumSpringGreen( void)    { return( CGColorMakeWithHexColor( CGHexColorMediumSpringGreen)); }
static inline CGColor   CGColorMakeMediumTurquoise( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumTurquoise)); }
static inline CGColor   CGColorMakeMediumVioletred( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumVioletRed)); }
static inline CGColor   CGColorMakeMidnightBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorMidnightBlue)); }
static inline CGColor   CGColorMakeMintCream( void)            { return( CGColorMakeWithHexColor( CGHexColorMintCream)); }
static inline CGColor   CGColorMakeMistyRose( void)            { return( CGColorMakeWithHexColor( CGHexColorMistyRose)); }
static inline CGColor   CGColorMakeMoccasin( void)             { return( CGColorMakeWithHexColor( CGHexColorMoccasin)); }
static inline CGColor   CGColorMakeNavajoWhite( void)          { return( CGColorMakeWithHexColor( CGHexColorNavajoWhite)); }
static inline CGColor   CGColorMakeNavy( void)                 { return( CGColorMakeWithHexColor( CGHexColorNavy)); }
static inline CGColor   CGColorMakeOldLace( void)              { return( CGColorMakeWithHexColor( CGHexColorOldLace)); }
static inline CGColor   CGColorMakeOlive( void)                { return( CGColorMakeWithHexColor( CGHexColorOlive)); }
static inline CGColor   CGColorMakeOliveDrab( void)            { return( CGColorMakeWithHexColor( CGHexColorOliveDrab)); }
static inline CGColor   CGColorMakeOrange( void)               { return( CGColorMakeWithHexColor( CGHexColorOrange)); }
static inline CGColor   CGColorMakeOrangeRed( void)            { return( CGColorMakeWithHexColor( CGHexColorOrangeRed)); }
static inline CGColor   CGColorMakeOrchid( void)               { return( CGColorMakeWithHexColor( CGHexColorOrchid)); }
static inline CGColor   CGColorMakePaleGoldenrod( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleGoldenrod)); }
static inline CGColor   CGColorMakePaleGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorPaleGreen)); }
static inline CGColor   CGColorMakePaleTurquoise( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleTurquoise)); }
static inline CGColor   CGColorMakePaleVioletRed( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleVioletRed)); }
static inline CGColor   CGColorMakePapayaWhip( void)           { return( CGColorMakeWithHexColor( CGHexColorPapayaWhip)); }
static inline CGColor   CGColorMakePeachPuff( void)            { return( CGColorMakeWithHexColor( CGHexColorPeachPuff)); }
static inline CGColor   CGColorMakePeru( void)                 { return( CGColorMakeWithHexColor( CGHexColorPeru)); }
static inline CGColor   CGColorMakePink( void)                 { return( CGColorMakeWithHexColor( CGHexColorPink)); }
static inline CGColor   CGColorMakePlum( void)                 { return( CGColorMakeWithHexColor( CGHexColorPlum)); }
static inline CGColor   CGColorMakePowderBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorPowderBlue)); }
static inline CGColor   CGColorMakePurple( void)               { return( CGColorMakeWithHexColor( CGHexColorPurple)); }
static inline CGColor   CGColorMakeRebeccaPurple( void)        { return( CGColorMakeWithHexColor( CGHexColorRebeccaPurple)); }
static inline CGColor   CGColorMakeRed( void)                  { return( CGColorMakeWithHexColor( CGHexColorRed)); }
static inline CGColor   CGColorMakeRosyBrown( void)            { return( CGColorMakeWithHexColor( CGHexColorRosyBrown)); }
static inline CGColor   CGColorMakeRoyalBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorRoyalBlue)); }
static inline CGColor   CGColorMakeSaddleBrown( void)          { return( CGColorMakeWithHexColor( CGHexColorSaddleBrown)); }
static inline CGColor   CGColorMakeSalmon( void)               { return( CGColorMakeWithHexColor( CGHexColorSalmon)); }
static inline CGColor   CGColorMakeSandyBrown( void)           { return( CGColorMakeWithHexColor( CGHexColorSandyBrown)); }
static inline CGColor   CGColorMakeSeaGreen( void)             { return( CGColorMakeWithHexColor( CGHexColorSeaGreen)); }
static inline CGColor   CGColorMakeSeashell( void)             { return( CGColorMakeWithHexColor( CGHexColorSeashell)); }
static inline CGColor   CGColorMakeSienna( void)               { return( CGColorMakeWithHexColor( CGHexColorSienna)); }
static inline CGColor   CGColorMakeSilver( void)               { return( CGColorMakeWithHexColor( CGHexColorSilver)); }
static inline CGColor   CGColorMakeSkyBlue( void)              { return( CGColorMakeWithHexColor( CGHexColorSkyBlue)); }
static inline CGColor   CGColorMakeSlateBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorSlateBlue)); }
static inline CGColor   CGColorMakeSlateGray( void)            { return( CGColorMakeWithHexColor( CGHexColorSlateGray)); }
static inline CGColor   CGColorMakeSnow( void)                 { return( CGColorMakeWithHexColor( CGHexColorSnow)); }
static inline CGColor   CGColorMakeSpringGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorSpringGreen)); }
static inline CGColor   CGColorMakeSteelBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorSteelBlue)); }
static inline CGColor   CGColorMakeTan( void)                  { return( CGColorMakeWithHexColor( CGHexColorTan)); }
static inline CGColor   CGColorMakeTeal( void)                 { return( CGColorMakeWithHexColor( CGHexColorTeal)); }
static inline CGColor   CGColorMakeThistle( void)              { return( CGColorMakeWithHexColor( CGHexColorThistle)); }
static inline CGColor   CGColorMakeTomato( void)               { return( CGColorMakeWithHexColor( CGHexColorTomato)); }
static inline CGColor   CGColorMakeTurquoise( void)            { return( CGColorMakeWithHexColor( CGHexColorTurquoise)); }
static inline CGColor   CGColorMakeViolet( void)               { return( CGColorMakeWithHexColor( CGHexColorViolet)); }
static inline CGColor   CGColorMakeWheat( void)                { return( CGColorMakeWithHexColor( CGHexColorWheat)); }
static inline CGColor   CGColorMakeWhite( void)                { return( CGColorMakeWithHexColor( CGHexColorWhite)); }
static inline CGColor   CGColorMakeWhiteSmoke( void)           { return( CGColorMakeWithHexColor( CGHexColorWhiteSmoke)); }
static inline CGColor   CGColorMakeYellow( void)               { return( CGColorMakeWithHexColor( CGHexColorYellow)); }
static inline CGColor   CGColorMakeYellowGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorYellowGreen)); }


#define CGColorDataTransparent          CGColorDataWithHexColor( 0x00000000)
#define CGColorDataClear                CGColorDataWithHexColor( 0x00000000)
#define CGColorDataPersianBlue          CGColorDataWithHexColor( 0x005ca9ff)

static inline CGColor   CGColorMakeTransparent( void)         { return( CGColorMakeWithHexColor( CGHexColorTransparent)); }
static inline CGColor   CGColorMakeClear ( void)              { return( CGColorMakeWithHexColor( CGHexColorClear)); }
static inline CGColor   CGColorMakePersianBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorPersianBlue)); }

#define CGColorDataAlizarinCrimson      CGColorDataWithHexColor( CGHexColorAlizarinCrimson)
#define CGColorDataBrightRed            CGColorDataWithHexColor( CGHexColorBrightRed)
#define CGColorDataCadmiumYellow        CGColorDataWithHexColor( CGHexColorCadmiumYellow)
#define CGColorDataDarkSienna           CGColorDataWithHexColor( CGHexColorDarkSienna)
#define CGColorDataIndianYellow         CGColorDataWithHexColor( CGHexColorIndianYellow)
#define CGColorDataMidnightBlack        CGColorDataWithHexColor( CGHexColorMidnightBlack)
#define CGColorDataPhthaloBlue          CGColorDataWithHexColor( CGHexColorPhthaloBlue)
#define CGColorDataPhthaloGreen         CGColorDataWithHexColor( CGHexColorPhthaloGreen)
#define CGColorDataPrussianBlue         CGColorDataWithHexColor( CGHexColorPrussianBlue)
#define CGColorDataSapGreen             CGColorDataWithHexColor( CGHexColorSapGreen)
#define CGColorDataTitaniumWhite        CGColorDataWithHexColor( CGHexColorTitaniumWhite)
#define CGColorDataVanDykeBrown         CGColorDataWithHexColor( CGHexColorVanDykeBrown)
#define CGColorDataYellowOchre          CGColorDataWithHexColor( CGHexColorYellowOchre)

static inline CGColor   CGColorMakeAlizarinCrimson( void)      { return( CGColorMakeWithHexColor( CGHexColorAlizarinCrimson)); }
static inline CGColor   CGColorMakeBrightRed( void)            { return( CGColorMakeWithHexColor( CGHexColorBrightRed)); }
static inline CGColor   CGColorMakeCadmiumYellow( void)        { return( CGColorMakeWithHexColor( CGHexColorCadmiumYellow)); }
static inline CGColor   CGColorMakeDarkSienna( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkSienna)); }
static inline CGColor   CGColorMakeIndianYellow( void)         { return( CGColorMakeWithHexColor( CGHexColorIndianYellow)); }
static inline CGColor   CGColorMakeMidnightBlack( void)        { return( CGColorMakeWithHexColor( CGHexColorMidnightBlack)); }
static inline CGColor   CGColorMakePhthaloBlue( void)          { return( CGColorMakeWithHexColor( CGHexColorPhthaloBlue)); }
static inline CGColor   CGColorMakePhthaloGreen( void)         { return( CGColorMakeWithHexColor( CGHexColorPhthaloGreen)); }
static inline CGColor   CGColorMakePrussianBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorPrussianBlue)); }
static inline CGColor   CGColorMakeSapGreen( void)             { return( CGColorMakeWithHexColor( CGHexColorSapGreen)); }
static inline CGColor   CGColorMakeTitaniumWhite( void)        { return( CGColorMakeWithHexColor( CGHexColorTitaniumWhite)); }
static inline CGColor   CGColorMakeVanDykeBrown( void)         { return( CGColorMakeWithHexColor( CGHexColorVanDykeBrown)); }
static inline CGColor   CGColorMakeYellowOchre( void)          { return( CGColorMakeWithHexColor( CGHexColorYellowOchre)); }


#define CGColorDataPapaya   CGColorDataWithHexColor( CGHexColorPapaya)
static inline CGColor       CGColorMakePapaya( void)
{
   return( CGColorMakeWithHexColor( CGHexColorPapaya));
}

// MEMO: *** this has to be kept in sync with mulle-hexcolor ***

#endif
