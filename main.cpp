#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <string>


std::string exec(const std::string& command){
	char buffer[256];
	std::string result = "";

	FILE* com = popen(command.c_str(), "r");
	if(!com){
		std::cout<<"popen FAILED"<<std::endl;
	}

	while(fgets(buffer, sizeof(buffer), com) != NULL){
		result += buffer;
	}

	int status = pclose(com);
	if(status == -1){
		std::cout<<"ERROR CLOSING COMMAND"<<std::endl;
	}


	return result;
}



int main(){

	std::string kernel = exec("uname -srm");
	std::string timedate = exec("date");
	std::string packages = exec("pacman -Q | wc | awk '{print $1}'");
	


	std::cout<<"Kernel: "<<kernel;
	std::cout<<"Packages: "<<packages;
	std::cout<<"Time and Date: "<<timedate;


	return 0;
}
