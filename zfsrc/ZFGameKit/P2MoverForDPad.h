/**
 * @file P2MoverForDPad.h
 * @brief P2Ext to move #P2Body with DPad
 */

#ifndef _ZFI_P2MoverForDPad_h_
#define _ZFI_P2MoverForDPad_h_

#include "P2World.h"
ZF_NAMESPACE_GLOBAL_BEGIN

/**
 * @brief P2Ext to move #P2Body with DPad
 */
zfclass ZFLIB_ZFGameKit P2MoverForDPad : zfextend P2Ext {
    ZFOBJECT_DECLARE(P2MoverForDPad, P2Ext)

public:
    /** @brief velocity when moving unit */
    ZFPROPERTY_ASSIGN(zffloat, p2_velocity, 10)
    /** @brief frame to ease when changing velocity */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeInFrame, 5)
    /** @brief frame to ease when changing velocity */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeOutFrame, 5)

    /**
     * @brief use which game pad to control, zfindexMax to disable
     *
     * when disabled, you may use #move to manually move
     */
    ZFPROPERTY_ASSIGN(zfindex, p2_gamePadIndex, 0)

protected:
    zfoverride
    virtual void p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate);
    zfoverride
    virtual void p2_extDetach(ZF_IN P2Body *owner);
    zfoverride
    virtual void p2_extUpdate(ZF_IN P2Body *owner);
private:
    zfbool _moving;
};

ZF_NAMESPACE_GLOBAL_END
#endif // #ifndef _ZFI_P2MoverForDPad_h_

