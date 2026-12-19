#pragma once

enum MessageType {
	ProjectImport
};

class MessageArges {
public:
	MessageArges(void* A, void* B, bool C,std::string D)
		:param_A(A), param_B(B), param_C(C), param_D(D) {
	}
private:
	void* param_A;
	void* param_B;
	bool  param_C;
	std::string param_D;
};