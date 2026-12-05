#include <bgame/impl.h>

#if defined( CGAMEDLL ) || defined( GAMEDLL ) 

///////////////////////////////////////////////////////////////////////////////

bool ammoTableNeedsUpdate = false;

void
BG_updateAmmoTable()
{
    if (!ammoTableNeedsUpdate)
        return;

    ammoTableNeedsUpdate = false;
    memcpy( ammoTableMP, ammoTableMP_BACKUP, sizeof(ammoTableMP) );

    if (cvars::bg_weapons.ivalue & SBW_FAIRRIFLES ) {

        /* Make the rifles even.
         * Essentially copy all bits from src to dest, restore mod field.
         */

        struct Data {
            const weapon_t src;
            const weapon_t dst;
        };

        Data dataList[] = {
            { WP_K43,       WP_GARAND },
            { WP_K43_SCOPE, WP_GARAND_SCOPE },
            { WP_KAR98,     WP_CARBINE },
            { WP_GPG40,     WP_M7 },
            { WP_NONE,      WP_NONE }
        };

        for (Data* data = dataList; data->src != WP_NONE; data++) {
            ammotable_t* src = GetAmmoTableData( data->src );
            ammotable_t* dst = GetAmmoTableData( data->dst );

            int saved_mod = dst->mod;
            memcpy( dst, src, sizeof(ammotable_t) );
            dst->mod = saved_mod;
        }
    }

    if (cvars::bg_wolfrof.ivalue) {
        ammoTableMP[WP_THOMPSON].nextShotTime = 110; // RTCW: 120
        ammoTableMP[WP_MP40].nextShotTime = 110; // RTCW: 100
        ammoTableMP[WP_STEN].nextShotTime = 110; // RTCW: 110
    }

    // Runtime ROF control (networked via Jaymodinfo)
    if (cvars::bg_rifleNextShot.ivalue > 0) {
        ammoTableMP[WP_GARAND].nextShotTime = cvars::bg_rifleNextShot.ivalue;
        ammoTableMP[WP_KAR98].nextShotTime = cvars::bg_rifleNextShot.ivalue;
        ammoTableMP[WP_CARBINE].nextShotTime = cvars::bg_rifleNextShot.ivalue;
        ammoTableMP[WP_K43].nextShotTime = cvars::bg_rifleNextShot.ivalue;
    }

    if (cvars::bg_smgNextShot.ivalue > 0) {
        ammoTableMP[WP_MP40].nextShotTime = cvars::bg_smgNextShot.ivalue;
        ammoTableMP[WP_THOMPSON].nextShotTime = cvars::bg_smgNextShot.ivalue;
        ammoTableMP[WP_STEN].nextShotTime = cvars::bg_smgNextShot.ivalue;
    }

    // Nade rate control
    if (cvars::bg_nadeNextShot.ivalue > 0) {
        ammoTableMP[WP_GRENADE_LAUNCHER].nextShotTime = cvars::bg_nadeNextShot.ivalue;
        ammoTableMP[WP_GRENADE_PINEAPPLE].nextShotTime = cvars::bg_nadeNextShot.ivalue;
    }
    if (cvars::bg_nadeFireDelay.ivalue > 0) {
        ammoTableMP[WP_GRENADE_LAUNCHER].fireDelayTime = cvars::bg_nadeFireDelay.ivalue;
        ammoTableMP[WP_GRENADE_PINEAPPLE].fireDelayTime = cvars::bg_nadeFireDelay.ivalue;
    }

    if (cvars::bg_shotgunNextShot.ivalue > 0) {
        ammoTableMP[WP_M97].nextShotTime = cvars::bg_shotgunNextShot.ivalue;
    }

    if (cvars::bg_ammoUnlimited.ivalue) {
        for (int i = 0; i < WP_NUM_WEAPONS; i++) {
            ammoTableMP[i].uses = 0;
            ammoTableMP[i].reloadTime = 0;
            ammoTableMP[i].maxHeat = 0;
            ammoTableMP[i].coolRate = 0;
        }
    }

    if (cvars::bg_ammoFireDelayNudge.ivalue) {
        for (int i = 0; i < WP_NUM_WEAPONS; i++)
            ammoTableMP[i].fireDelayTime += cvars::bg_ammoFireDelayNudge.ivalue;
    }

    if (cvars::bg_ammoNextDelayNudge.ivalue) {
        for (int i = 0; i < WP_NUM_WEAPONS; i++)
            ammoTableMP[i].nextShotTime += cvars::bg_ammoNextDelayNudge.ivalue;
    }

    Com_Printf( "^?Weapons Table Updated\n" );
}

///////////////////////////////////////////////////////////////////////////////

#endif // CGAMEDLL, GAMEDLL

///////////////////////////////////////////////////////////////////////////////

bool BG_IsPercent(const char* str)
{
    while (*str) {
        if (*str == '%')
            return true;
        if (*str < '0' || *str > '9')
            return false;
        str++;
    }

    return false;
}

///////////////////////////////////////////////////////////////////////////////
