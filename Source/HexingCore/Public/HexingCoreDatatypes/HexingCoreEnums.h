// written by @julia.hx - published under MIT license

#pragma once

#include "HexingCoreEnums.generated.h"

UENUM(BlueprintType)
enum EHexingDeviceState : uint8
{
	Active,
	Bypassed
};

UENUM(BlueprintType)
enum EHexingTransportState : uint8
{
	None,
	Init,
	PreparePlay,
	Play,
	Stop
};

UENUM(BlueprintType)
enum EHexingEasingMode : uint8
{
	NoEasing,
	Bezier,
	Parametric,
	InSine,
	OutSine,
	InOutSine,
	InQuad,
	OutQuad,
	InOutQuad,
	InCubic,
	OutCubic,
	InOutCubic
};

UENUM(BlueprintType)
enum EHexingSelectionMode : uint8
{
	Static,
	Cycle,
	Sequence,
	Shuffle,
	Random,
	Scalar
};

UENUM(BlueprintType)
enum EHexingTransformValueType : uint8
{
	TransformLocation,
	TransformRotation,
	TransformScale
};

UENUM(BlueprintType)
enum EHexingAnimationType : uint8
{
	Pop,
	Pinch,
	Wiggle,
	AnimCurve
};
