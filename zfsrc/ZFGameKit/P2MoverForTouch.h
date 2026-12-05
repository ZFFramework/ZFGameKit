/**
 * @file P2MoverForTouch.h
 * @brief P2Ext to move #P2Body with touch
 */

#ifndef _ZFI_P2MoverForTouch_h_
#define _ZFI_P2MoverForTouch_h_

#include "P2World.h"
ZF_NAMESPACE_GLOBAL_BEGIN

/**
 * @brief P2Ext to move #P2Body with touch
 */
zfclass ZFLIB_ZFGameKit P2MoverForTouch : zfextend P2Ext {
    ZFOBJECT_DECLARE_WITH_CUSTOM_CTOR(P2MoverForTouch, P2Ext)

public:
    /**
     * @brief whether relative move mode
     *
     * -  false: body would be moved to touch position
     * -  true: body would be moved when touch move, relative to touch down position
     */
    ZFPROPERTY_ASSIGN(zfbool, p2_relativeMode)

    /** @brief extra offset to fix move position, note not work for #p2_relativeMode */
    ZFPROPERTY_ASSIGN(ZFUIPoint, p2_offset, ZFUIPointCreate(0, 2))

public:
    /** @brief velocity when moving unit */
    ZFPROPERTY_ASSIGN(zffloat, p2_velocity, 10)
    /** @brief frame to ease when changing velocity */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeInFrame, 5)
    /** @brief frame to ease when changing velocity */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeOutFrame, 5)

protected:
    zfoverride
    virtual void p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate);
    zfoverride
    virtual void p2_extDetach(ZF_IN P2Body *owner);

private:
    ZFListener _onTouch;
    ZFUIPoint _targetDownPos;
    ZFUIPoint _touchDownPos;
protected:
    /** @cond ZFPrivateDoc */
    P2MoverForTouch(void)
    : _onTouch()
    , _targetDownPos()
    , _touchDownPos()
    {}
    /** @endcond */
};

ZF_NAMESPACE_GLOBAL_END
#endif // #ifndef _ZFI_P2MoverForTouch_h_

