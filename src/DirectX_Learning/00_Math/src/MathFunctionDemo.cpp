#include "MathFunctionDemo.h"

#include <iostream>

#include <Windows.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>

//using namespace std;
using namespace DirectX;  // defines +/-/* operations for XMVECTORs
using namespace DirectX::PackedVector;



inline std::ostream& XM_CALLCONV operator<<(std::ostream& os, FXMVECTOR v) {
	XMFLOAT3 dest;
	XMStoreFloat3(&dest, v);

	os << "(" << dest.x << ", " << dest.y << ", " << dest.z << ")";
	return os;
}

void demo::runFunctionDemo() {
	std::cout << "--- Math Function Demo ---" << std::endl;

	std::cout.setf(std::ios_base::boolalpha);

	std::cout << std::endl << std::endl;
	if (!XMVerifyCPUSupport())
	{
		std::cout << "DirectX Math not supported!";
	}
	else {
		std::cout << "DirectX Math supported!";
	}

	std::cout << std::endl << std::endl;

	XMVECTOR n = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
	XMVECTOR u = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
	XMVECTOR v = XMVectorSet(-2.0f, 1.0f, -3.0f, 0.0f);
	XMVECTOR w = XMVectorSet(0.707f, 0.707f, 0.0f, 0.0f);

	// Vector addition: XMVECTOR operator +
	XMVECTOR a = u + v;

	// Vector subtraction: XMVECTOR operator -
	XMVECTOR b = u - v;

	// Scalar multiplication: XMVECTOR operator *
	XMVECTOR c = 10.0f * u;

	// ||u||
	XMVECTOR L = XMVector3Length(u);

	// d = u / ||u||
	XMVECTOR d = XMVector3Normalize(u);

	// s = u dot v
	XMVECTOR s = XMVector3Dot(u, v);

	// e = u x v
	XMVECTOR e = XMVector3Cross(u, v);

	// Find proj_n(w) and perp_n(w)
	XMVECTOR projW;
	XMVECTOR perpW;
	XMVector3ComponentsFromNormal(&projW, &perpW, w, n);

	// Does projW + perpW == w?
	bool equal = XMVector3Equal(projW + perpW, w) != 0;
	bool notEqual = XMVector3NotEqual(projW + perpW, w) != 0;

	// The angle between projW and perpW should be 90 degrees.
	XMVECTOR angleVec = XMVector3AngleBetweenVectors(projW, perpW);
	float angleRadians = XMVectorGetX(angleVec);
	float angleDegrees = XMConvertToDegrees(angleRadians);

	std::cout << "u = " << u << std::endl;
	std::cout << "v = " << v << std::endl;
	std::cout << "w = " << w << std::endl;
	std::cout << "n = " << n << std::endl;
	std::cout << "a = u + v = " << a << std::endl;
	std::cout << "b = u - v = " << b << std::endl;
	std::cout << "c = 10 * u = " << c << std::endl;
	std::cout << "d = u / ||u|| = " << d << std::endl;
	std::cout << "e = u x v = " << e << std::endl;
	std::cout << "L = ||u|| = " << L << std::endl;
	std::cout << "s = u.v = " << s << std::endl;
	std::cout << "projW = " << projW << std::endl;
	std::cout << "perpW = " << perpW << std::endl;
	std::cout << "projW + perpW == w = " << equal << std::endl;
	std::cout << "projW + perpW != w = " << notEqual << std::endl;
	std::cout << "angle = " << angleDegrees << std::endl;


	std::cout << "------------------------\n\n";
};








