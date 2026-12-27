// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith

/*
 * Resource-owned Islamic arithmetic families.
 *
 * Civil/tabular arithmetic and the bounded Umm al-Qura table stay in one
 * module so their epochs, month rules and conversion boundaries are reviewed
 * together.  No locale presentation lives here.
 */

#include "calendar-arithmetic-internal.h"

#include "integer-math.h"
#include "julian-day.h"

enum
{
    CALENDAR_ISLAMIC_CIVIL_EPOCH_JDN = 1948440,
    CALENDAR_ISLAMIC_TBLA_EPOCH_JDN = 1948439
};

#define UMM_AL_QURA_FIRST_YEAR G_GINT64_CONSTANT(1300)
#define UMM_AL_QURA_LAST_YEAR G_GINT64_CONSTANT(1600)
#define UMM_AL_QURA_FIRST_JDN G_GINT64_CONSTANT(2408762)

/*
 * AH 1343-1500 uses the recorded Umm al-Qura month boundaries from
 * HijriDate 2.7.0 (hijridate/ummalqura.py, MONTH_STARTS + 2400000).
 * Copyright (c) Mohammed Alshehri. See docs/HijriDate-LICENSE.txt.
 * Retain the earlier CLDR-compatible projection outside that interval.
 * The last month before AH 1343 ends at the first recorded boundary.
 * Two bits per month encode days minus 28, Muharram first. The historical
 * data includes 28- and 31-day months that a one-bit mask cannot encode.
 */
static const guint32 umm_al_qura_month_masks[] = {
    0x999999U, 0xA66665U, 0xA9A596U, 0x69A665U, 0x69A999U, 0x5A69A5U, 0x9999A6U,
    0x666666U, 0x699996U, 0x6A9659U, 0x9A9996U, 0x66A665U, 0x99A699U, 0x6666A5U,
    0xA659A6U, 0x699666U, 0x6A6599U, 0x9A6665U, 0x9A6999U, 0x6699A6U, 0x6599A9U,
    0x9965AAU, 0x66566AU, 0x69959AU, 0x699966U, 0x99A666U, 0x59A669U, 0x96669AU,
    0x6596A6U, 0x9965A6U, 0xA65969U, 0xA69666U, 0x6699A5U, 0x969A69U, 0x599A99U,
    0x99669AU, 0x66599AU, 0x999666U, 0x69A599U, 0x99A996U, 0x59AA65U, 0x966A69U,
    0x599A68U, 0x9A6A2AU, 0x599999U, 0x99D8A6U, 0x5A6969U, 0x5A69A5U, 0x999A5CU,
    0x999A8EU, 0x6659A6U, 0x9995A6U, 0x999999U, 0x9A6696U, 0x666999U, 0x9999A6U,
    0x599A59U, 0x99999AU, 0xA65969U, 0xA99659U, 0x99999AU, 0x999999U, 0x999999U,
    0x99999AU, 0x9998A9U, 0x99999AU, 0x999999U, 0x999999U, 0x99999AU, 0x999A69U,
    0x999999U, 0x99666AU, 0x66659AU, 0x666666U, 0x999A5AU, 0x999969U, 0x65A999U,
    0x96669AU, 0x999999U, 0x666666U, 0x999999U, 0x9A6599U, 0x9A6966U, 0x669999U,
    0x999999U, 0x9A59A9U, 0xA5999AU, 0x59999AU, 0x699999U, 0x99999AU, 0x999A65U,
    0x99999AU, 0x59999AU, 0x99599AU, 0x999969U, 0x9A6599U, 0x9A9966U, 0x669999U,
    0x999A66U, 0x666669U, 0xA6599AU, 0x666599U, 0xA99966U, 0x6A6659U, 0x69A996U,
    0x5A6999U, 0x9999A6U, 0x666666U, 0x999966U, 0x9A6659U, 0x9A9996U, 0x669A65U,
    0x969A99U, 0x65A69AU, 0x5966A6U, 0x6659A6U, 0x999966U, 0x99A665U, 0x99A999U,
    0x6669A6U, 0x659AA6U, 0x595AA6U, 0x9656A6U, 0x999666U, 0x9A6599U, 0x9A6699U,
    0x6669A6U, 0x599A69U, 0x965A9AU, 0x65969AU, 0x696666U, 0x699996U, 0x6A6665U,
    0x9A6999U, 0x6669A5U, 0x9999A6U, 0x666666U, 0x9A5996U, 0x9A9659U, 0x9A9996U,
    0x66A665U, 0x99A699U, 0x666699U, 0x99999AU, 0x669666U, 0x6A6596U, 0x6A6965U,
    0x9A9999U, 0x669A66U, 0x599A69U, 0x996669U, 0xA65999U, 0xA99666U, 0x6A5999U,
    0x6A6666U, 0x5A6699U, 0x9666A6U, 0x65969AU, 0x9965A6U, 0xA65969U, 0xA6665AU,
    0x669999U, 0x9999A6U, 0x659A69U, 0x99666AU, 0x66596AU, 0x999666U, 0x9A6599U,
    0x9A6666U, 0x5A69A5U, 0x9699A9U, 0x659A69U, 0x999669U, 0x9A6599U, 0xA69966U,
    0x66A659U, 0x66A696U, 0x59A6A5U, 0x9669A6U, 0x6599A6U, 0x696666U, 0x69A659U,
    0x9A6996U, 0x5A6A65U, 0x969A69U, 0x65A66AU, 0x59999AU, 0x66659AU, 0x699966U,
    0x6A6659U, 0x9A6996U, 0x66699AU, 0x5999A6U, 0x9665A6U, 0xA59666U, 0xA66599U,
    0xA99966U, 0x69A599U, 0x99A666U, 0x666669U, 0xA5966AU, 0x99959AU, 0xA66569U,
    0xA6995AU, 0x66A599U, 0x99A669U, 0x65A69AU, 0x59699AU, 0x96659AU, 0x999966U,
    0x9A6659U, 0x9A6996U, 0x666A66U, 0x566A69U, 0x959A6AU, 0x59669AU, 0x66599AU,
    0x666966U, 0x669A65U, 0x96A699U, 0x65A9A6U, 0x5669A6U, 0x959A69U, 0x999969U,
    0xA66659U, 0xA69996U, 0x66A665U, 0x99A699U, 0x96669AU, 0x65999AU, 0x69665AU,
    0x6A5996U, 0x6A6959U, 0x9A9996U, 0x669A59U, 0x999A66U, 0x666666U, 0x9A5966U,
    0xA69659U, 0xA9A596U, 0x69A659U, 0x99A996U, 0x66699AU, 0x65999AU, 0x996666U,
    0xA65996U, 0xA66665U, 0xA69999U, 0x969A66U, 0x659A99U, 0x995A9AU, 0x65969AU,
    0x9965A6U, 0x999999U, 0x99A666U, 0x59A699U, 0x9666A6U, 0x6566A9U, 0x9959A9U,
    0xA59699U, 0xA66666U, 0x699A59U, 0x699A96U, 0x659A99U, 0x9966A6U, 0x6659A6U,
    0x999666U, 0x9A6659U, 0x9A9995U, 0x9A9A65U, 0x669A96U, 0x59A699U, 0x966699U,
    0x9A6599U, 0xA69965U, 0xA9A656U, 0x69A995U, 0x9A6999U, 0x6669A6U, 0x665A66U,
    0x699666U, 0xA66599U, 0xA69995U, 0xA6A665U, 0x69A699U, 0x66669AU, 0x5996A6U,
    0x69599AU, 0x9A5666U, 0x9A6599U, 0x9A9666U, 0x669999U, 0x9999A9U, 0x9659A9U,
    0xA595AAU, 0x66596AU, 0x699666U, 0x699999U, 0x99A669U, 0x6666A6U, 0x5996A6U,
};

/* Cumulative days since AH 1300, including the exclusive upper bound. */
static const guint32 umm_al_qura_year_offsets[] = {
    0U, 354U, 708U, 1063U, 1417U, 1772U, 2126U, 2481U, 2835U, 3189U,
    3543U, 3898U, 4252U, 4607U, 4961U, 5316U, 5670U, 6024U, 6378U, 6733U,
    7088U, 7442U, 7797U, 8151U, 8505U, 8859U, 9214U, 9568U, 9923U, 10277U,
    10631U, 10985U, 11340U, 11694U, 12049U, 12403U, 12758U, 13112U, 13466U, 13820U,
    14175U, 14529U, 14884U, 15237U, 15593U, 15946U, 16301U, 16655U, 17009U, 17363U,
    17719U, 18073U, 18427U, 18781U, 19136U, 19490U, 19845U, 20198U, 20553U, 20907U,
    21261U, 21616U, 21970U, 22324U, 22679U, 23033U, 23388U, 23742U, 24096U, 24451U,
    24806U, 25160U, 25515U, 25869U, 26223U, 26578U, 26932U, 27286U, 27641U, 27995U,
    28349U, 28703U, 29057U, 29412U, 29766U, 30120U, 30475U, 30830U, 31184U, 31538U,
    31893U, 32247U, 32602U, 32956U, 33310U, 33664U, 34018U, 34373U, 34727U, 35082U,
    35436U, 35791U, 36144U, 36499U, 36853U, 37208U, 37562U, 37917U, 38271U, 38625U,
    38979U, 39334U, 39688U, 40043U, 40398U, 40752U, 41106U, 41460U, 41814U, 42169U,
    42524U, 42879U, 43233U, 43587U, 43941U, 44295U, 44650U, 45005U, 45359U, 45714U,
    46068U, 46422U, 46776U, 47130U, 47485U, 47839U, 48194U, 48548U, 48902U, 49256U,
    49611U, 49965U, 50320U, 50674U, 51029U, 51383U, 51737U, 52091U, 52446U, 52801U,
    53155U, 53509U, 53863U, 54218U, 54572U, 54927U, 55281U, 55636U, 55990U, 56344U,
    56698U, 57053U, 57407U, 57762U, 58116U, 58471U, 58825U, 59179U, 59533U, 59888U,
    60242U, 60597U, 60951U, 61305U, 61659U, 62014U, 62368U, 62723U, 63077U, 63432U,
    63786U, 64140U, 64494U, 64849U, 65203U, 65558U, 65913U, 66267U, 66621U, 66975U,
    67329U, 67684U, 68039U, 68393U, 68747U, 69101U, 69455U, 69810U, 70164U, 70519U,
    70873U, 71228U, 71582U, 71936U, 72291U, 72645U, 73000U, 73355U, 73709U, 74063U,
    74417U, 74771U, 75126U, 75481U, 75835U, 76190U, 76544U, 76898U, 77252U, 77606U,
    77961U, 78316U, 78670U, 79024U, 79378U, 79732U, 80087U, 80441U, 80796U, 81151U,
    81505U, 81859U, 82213U, 82567U, 82922U, 83276U, 83631U, 83985U, 84339U, 84693U,
    85048U, 85402U, 85757U, 86112U, 86466U, 86820U, 87174U, 87528U, 87883U, 88238U,
    88592U, 88947U, 89301U, 89655U, 90009U, 90364U, 90718U, 91073U, 91427U, 91781U,
    92135U, 92490U, 92844U, 93199U, 93553U, 93908U, 94262U, 94616U, 94970U, 95324U,
    95679U, 96034U, 96388U, 96742U, 97096U, 97450U, 97805U, 98159U, 98514U, 98869U,
    99223U, 99577U, 99931U, 100285U, 100640U, 100995U, 101350U, 101704U, 102058U, 102412U,
    102766U, 103121U, 103475U, 103830U, 104184U, 104539U, 104893U, 105247U, 105601U, 105956U,
    106311U, 106665U,
};

G_STATIC_ASSERT(G_N_ELEMENTS(umm_al_qura_month_masks) == 301);
G_STATIC_ASSERT(G_N_ELEMENTS(umm_al_qura_year_offsets) == 302);


static gint
umm_al_qura_month_length(gint64 year,
                         gint month)
{
    guint32 mask;

    if (year < UMM_AL_QURA_FIRST_YEAR || year > UMM_AL_QURA_LAST_YEAR ||
        month < 1 || month > 12)
    {
        return 0;
    }

    mask = umm_al_qura_month_masks[year - UMM_AL_QURA_FIRST_YEAR];
    return 28 + (gint)((mask >> (2 * (12 - month))) & 3U);
}

static gint64
umm_al_qura_to_jdn(gint64 year,
                    gint month,
                    gint day)
{
    gint64 result;
    gint current_month;

    if (year < UMM_AL_QURA_FIRST_YEAR || year > UMM_AL_QURA_LAST_YEAR ||
        month < 1 || month > 12)
    {
        return G_MAXINT64;
    }

    if (day < 1 || day > umm_al_qura_month_length(year, month))
        return G_MAXINT64;

    result = calendar_i64_add_saturating(
        UMM_AL_QURA_FIRST_JDN,
        umm_al_qura_year_offsets[year - UMM_AL_QURA_FIRST_YEAR]);
    for (current_month = 1; current_month < month; current_month++)
    {
        result = calendar_i64_add_saturating(
            result, umm_al_qura_month_length(year, current_month));
    }
    return calendar_i64_add_saturating(result, day - 1);
}

static gboolean
umm_al_qura_from_jdn(gint64 jdn,
                     CalendarCalendarFields *fields)
{
    const gint64 day_offset = calendar_i64_subtract_saturating(
        jdn, UMM_AL_QURA_FIRST_JDN);
    gsize low = 0;
    gsize high = G_N_ELEMENTS(umm_al_qura_month_masks);
    gsize year_index;
    gint64 day_of_year;
    gint month = 1;

    if (day_offset < 0 ||
        day_offset >= (gint64)umm_al_qura_year_offsets[
            G_N_ELEMENTS(umm_al_qura_year_offsets) - 1])
    {
        return FALSE;
    }

    while (low + 1 < high)
    {
        const gsize middle = low + (high - low) / 2;

        if ((gint64)umm_al_qura_year_offsets[middle] <= day_offset)
            low = middle;
        else
            high = middle;
    }
    year_index = low;
    day_of_year = calendar_i64_subtract_saturating(
        day_offset, umm_al_qura_year_offsets[year_index]);

    while (month < 12)
    {
        const gint length = umm_al_qura_month_length(
            UMM_AL_QURA_FIRST_YEAR + (gint64)year_index, month);

        if (day_of_year < length)
            break;
        day_of_year = calendar_i64_subtract_saturating(
            day_of_year, length);
        month++;
    }

    *fields = (CalendarCalendarFields){
        .year = UMM_AL_QURA_FIRST_YEAR + (gint64)year_index,
        .month = month,
        .day = (gint)day_of_year + 1,
        .auxiliary = 0,
        .special = FALSE
    };
    return TRUE;
}

gboolean
calendar_arithmetic_islamic_fields_from_jdn(
    CalendarCalendarMode mode,
    gint64 jdn,
    CalendarCalendarFields *fields)
{
    (void)mode;
    switch (mode)
    {
        
        
        case CALENDAR_CALENDAR_MODE_ISLAMIC_UMM_AL_QURA:
            return umm_al_qura_from_jdn(jdn, fields);
        default:
            return FALSE;
    }
}

gint64
calendar_arithmetic_islamic_fields_to_jdn(
    CalendarCalendarMode mode,
    gint64 year,
    gint month,
    gint day)
{
    (void)mode;
    switch (mode)
    {
        
        
        case CALENDAR_CALENDAR_MODE_ISLAMIC_UMM_AL_QURA:
            return umm_al_qura_to_jdn(year, month, day);
        default:
            return G_MAXINT64;
    }
}

gint
calendar_arithmetic_islamic_month_length(
    CalendarCalendarMode mode,
    gint64 year,
    gint month)
{
    (void)mode;
    switch (mode)
    {
        
        case CALENDAR_CALENDAR_MODE_ISLAMIC_UMM_AL_QURA:
            return umm_al_qura_month_length(year, month);
        default:
            return 0;
    }
}

gboolean
calendar_arithmetic_islamic_year_supported(
    CalendarCalendarMode mode,
    gint64 year)
{
    (void)mode;
    switch (mode)
    {
        
        case CALENDAR_CALENDAR_MODE_ISLAMIC_UMM_AL_QURA:
            return year >= UMM_AL_QURA_FIRST_YEAR &&
                   year <= UMM_AL_QURA_LAST_YEAR;
        default:
            return FALSE;
    }
}
