/**
 * @file P2MoverForPosition.h
 * @brief P2Ext to move #P2Body's position
 */

#ifndef _ZFI_P2MoverForPosition_h_
#define _ZFI_P2MoverForPosition_h_

#include "P2World.h"
ZF_NAMESPACE_GLOBAL_BEGIN

/**
 * @brief P2Ext to move #P2Body's position
 */
zfclass ZFLIB_ZFGameKit P2MoverForPosition : zfextend P2Ext {
    ZFOBJECT_DECLARE_WITH_CUSTOM_CTOR(P2MoverForPosition, P2Ext)

public:
    /** @brief frame to ease when moving */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeInFrame, 5)
    ZFPROPERTY_ON_UPDATE_DECLARE(zfindex, p2_easeInFrame)
    /** @brief frame to ease when moving */
    ZFPROPERTY_ASSIGN(zfindex, p2_easeOutFrame, 5)
    ZFPROPERTY_ON_UPDATE_DECLARE(zfindex, p2_easeOutFrame)

public:
    /**
     * @brief move by velocity
     *
     * after called, body would keep moving with (x, y) direction of velocity,
     * until manually call p2_moveByVelocity(ZFUIPointZero()) or #p2_moveByTarget to stop,
     * related events:
     * -  #E_P2MoveByVelocityStart
     * -  #E_P2MoveByVelocityStop
     */
    ZFMETHOD_DECLARE_1(void, p2_moveByVelocity
            , ZFMP_IN(const ZFUIPoint &, v)
            )
    /** @brief see #p2_moveByVelocity, ZFUIPointZero if not moving by velocity */
    ZFMETHOD_DECLARE_0(const ZFUIPoint &, p2_moveByVelocity)

public:
    /**
     * @brief move by target position
     *
     * after called, body would try to move to specified position,
     * related events:
     * -  #E_P2MoveByTargetStart
     * -  #E_P2MoveByTargetStop
     */
    ZFMETHOD_DECLARE_2(void, p2_moveByTarget
            , ZFMP_IN(const ZFUIPoint &, v)
            , ZFMP_IN_OPT(zffloat, velocityMax, 20)
            )
    /** @brief see #p2_moveByTarget, #P2PointMax if not moving by target */
    ZFMETHOD_DECLARE_0(const ZFUIPoint &, p2_moveByTarget)
    /** @brief see #p2_moveByTarget, 0 if not moving by target */
    ZFMETHOD_DECLARE_0(zffloat, p2_moveByTargetVelocity)

protected:
    zfoverride
    virtual void p2_extAttach(ZF_IN P2Body *owner, ZF_IN_OUT zfbool &listenOnUpdate);
    zfoverride
    virtual void p2_extDetach(ZF_IN P2Body *owner);
    zfoverride
    virtual void p2_extUpdate(ZF_IN P2Body *owner);

private:
    /*
     * * _easeFrame
     *     * 0 : idle
     *     * >0 : start moving, increasing velocity, from (0, easeInFrame]
     *     * <0 : stop moving, decreasing velocity, from [-easeOutFrame, 0)
     * * for p2_moveByVelocity:
     *     * _value : the value of #p2_moveByVelocity
     *     * _valueTmp : prev velocity to achieve ease when set #p2_moveByVelocity to zero
     * * for p2_moveByTarget:
     *     * _value : the target position to move to
     *     * _valueTmp.x : the velocityMax to move
     */
    zfbool _moveByVelocity;
    zfbool _moveByTarget;
    zfint _easeFrame;
    ZFUIPoint _value; // ZFUIPointZero if not #p2_move
    ZFUIPoint _valueTmp;
protected:
    /** @cond ZFPrivateDoc */
    P2MoverForPosition(void)
    : _moveByVelocity()
    , _moveByTarget()
    , _easeFrame()
    , _value()
    , _valueTmp()
    {}
    /** @endcond */
};

ZF_NAMESPACE_GLOBAL_END
#endif // #ifndef _ZFI_P2MoverForPosition_h_

