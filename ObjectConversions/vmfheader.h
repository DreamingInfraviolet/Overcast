#pragma once
struct VMFHeader
{
	unsigned version = 1;
	unsigned vertCount;
	unsigned indexCount;
	float minBoundingPointX;
	float minBoundingPointY;
	float minBoundingPointZ;
	float maxBoundingPointX;
	float maxBoundingPointY;
	float maxBoundingPointZ;;
};