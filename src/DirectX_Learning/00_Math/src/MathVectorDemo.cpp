#include "MathVectorDemo.h"

#include <iostream>

#include <Windows.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>



// Makros do not use namespaces

// Overloading << operator to be able to print our Vectors
// inline so that we can init multiple times: 
//		better way: declare it in one Header, define it in one cpp source file
inline std::ostream& XM_CALLCONV operator<<(std::ostream& os, DirectX::FXMVECTOR v)
{
	DirectX::XMFLOAT3 dest;
	DirectX::XMStoreFloat3(&dest, v);

	os << "(" << dest.x << ", " << dest.y << ", " << dest.z << ")";
	return os;
}



void demo::runVectorDemo() {
	std::cout << "--- Math Vector Demo ---" << std::endl;

	

	// Set that bool values are printed as "true"/"false"
	std::cout.setf(std::ios_base::boolalpha);

	// Check hardware support for SSE2 (SMID) -> Pentium4, AMD K8, and above
	std::cout << std::endl;
	if (!DirectX::XMVerifyCPUSupport()) 
	{
		std::cout << "DirectX Math not supported!";
	}
	else {
		std::cout << "DirectX Math supported!";
	}

	std::cout << std::endl << std::endl;

	// Create Vectors
	DirectX::XMVECTOR p = DirectX::XMVectorZero();
	DirectX::XMVECTOR q = DirectX::XMVectorSplatOne();
	DirectX::XMVECTOR u = DirectX::XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
	DirectX::XMVECTOR v = DirectX::XMVectorReplicate(-2.0f);
	DirectX::XMVECTOR w = DirectX::XMVectorSplatZ(u);

	std::cout << "p = " << p << std::endl;
	std::cout << "q = " << q << std::endl;
	std::cout << "u = " << u << std::endl;
	std::cout << "v = " << v << std::endl;
	std::cout << "w = " << w << std::endl;

	std::cout << "------------------------\n\n";

}












