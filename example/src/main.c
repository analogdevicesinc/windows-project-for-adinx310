
/* 
 * Copyright 2024 Analog Devices, Inc.
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * 
 *     https://www.apache.org/licenses/LICENSE-2.0
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdio.h>
#include <Windows.h>
#include "SES_example_config.h"
#include "SES_codes.h"
#include "SES_switch.h"


/*Main*/ 

int main(int argc, char* argv[])
{
	char ch;
	int protoSel;
	printf("\n------------------ ADINx310 Configuration Wizard ------------------\n\n");

	/*Modify CONFIG_OVER_SPI if using SPI*/
	if (SES_OK == sesConfig()) {
		sesGetAppInfo_Example();
		
		//printf("-----------ADINx310 Protocol Initialization-----------\n");
		printf("\n");
		printf("+----------------------------------------------------------+\n");
		printf("|             ADINx310 Protocol Initialization             |\n");
		printf("+----------------------------------------------------------+\n");
		printf("\n");
		printf("Select Initialization Mode:\n");
		printf("--------------------------------------------------\n");
		printf(" 1. Default Configuration\n");
		printf(" 2. Redundancy Protocol Initialization (HSR/PRP/HSR-Redbox/PRP-Redbox)\n");
		printf(" 3. Configure as per configuration.h\n");
		printf("--------------------------------------------------\n");

		scanf("%d", &protoSel);
		sesProtocolInitialization_Example(protoSel);
		

		printf("\n\n-------- ADINx310 initialization done -------\n\n");
	}
	else {          
		printf("\n-------- ADINx310 initialization failed -------\n");	
	}

	while (1)
	{
		printf("\n");
		printf("Press Q to quit: ");
		scanf(" %c", &ch);
		if (ch == 'q' || ch == 'Q')
			break;
	}

	printf("Resetting the Switch and Exiting!!\n");
	SES_SystemReset();
	Sleep(3000);

 	printf("\n--END--\n"); 
    return(0);
}




