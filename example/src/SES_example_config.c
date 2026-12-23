/* 
 * Copyright 2025 Analog Devices, Inc.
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
#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_configuration.h"
#include "SES_codes.h"
#include "SES_example_time_synchronization.h"
#include "SES_example_switch.h"


int32_t getPorts() {

	SES_interfaceDescriptor_t interfaceArray[SES_MAX_INTERFACES];
	SES_MX_GetInterfaces((sesID_t) 0, &interfaceArray, sizeof(interfaceArray));
	printf("Number of Ports %d\n", interfaceArray[0].numPorts);
	return interfaceArray[0].numPorts;
	
}


/*SES Configuration code*/
int32_t sesConfig(void) {

	int32_t rv;
	int32_t boardType;
	int32_t numPorts;
	uint8_t sesPrimaryMac[6] = SES_PRIMARY_MAC;
	int interfaceId = NULL;
	sesID_t deviceId = NULL;

	printf("ADINx310 Configuration Started\n");
	printf("Enter the ADINx310 details\n 1: For ADIN6310 or ADIN3310\n 2: For Field Switch\n");
	scanf("%d", &boardType);
	

	/*
	*Port configuration for ADIN6310
	*/
	const SES_portInit_t portConfiguration6310[6] = {
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1300, {true, 0, 0, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 0, SES_phyADIN1300, {true, 0, 1, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 0, SES_phyADIN1300, {true, 0, 2, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 0, SES_phyADIN1300, {true, 0, 4, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 0, SES_phyADIN1300, {true, 0, 8, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 0, SES_phyADIN1300, {true, 0, 9, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}}
	};

	/*
	*Port configuration for ADIN3310
	*/
	const SES_portInit_t portConfiguration3310[3] = {
			{ 1, SES_rgmiiMode,{ 0, 0, 0 }, 1, SES_phyADIN1300, { true, 0, 0, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix } },
			{ 1, SES_rgmiiMode,{ 0, 0, 0 }, 1, SES_phyADIN1300, { true, 0, 1, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix } },
			{ 1, SES_rgmiiMode,{ 0, 0, 0 }, 1, SES_phyADIN1300, { true, 0, 2, SES_phySpeed1000,	SES_phyDuplexModeFull, SES_autoMdix } }
	};

	/*
	*Port configuration for Field Switch Board
	*/
	const SES_portInit_t portConfigurationFieldSwitch[6] = {
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1100, {true, 1, 0, SES_phySpeed10, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1100, {true, 1, 1, SES_phySpeed10, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1300, {true, 1, 6, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1300, {true, 1, 5, SES_phySpeed1000, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1100, {true, 1, 2, SES_phySpeed10, SES_phyDuplexModeFull, SES_autoMdix}},
		{ 1, SES_rgmiiMode, { 0, 0, 0 }, 1, SES_phyADIN1100, {true, 1, 3, SES_phySpeed10, SES_phyDuplexModeFull, SES_autoMdix}}
	};

	/*
	*SES Configuration Over SPI
	*/
#ifdef ENABLE_SPI
	SES_driverFunctions_t driverFunctions = {
		.init_p = SES_PORT_SPI_Init,
		.release_p = SES_PORT_SPI_Release,
		.sendMessage_p = SES_PORT_SPI_SendMessage
	};

	SES_PORT_ft4222InitParams_t initParameter = {
		.baseLocationId = SES_PORT_SPI_SINGLE_FT4222,
		.chipSelect = 0,
		.spiMode = SES_PORT_SPI_singleMode
	};
	printf("SES Configuration Over SPI\n");
	rv = SES_Init();
	if (rv == SES_PORT_OK) {
		rv = SES_AddHwInterface(&initParameter, &driverFunctions, &interfaceId);
		if (rv == SES_PORT_OK) {
			rv = SES_AddDevice(interfaceId, sesPrimaryMac, &deviceId);
			if (rv == SES_PORT_OK) {
				numPorts = getPorts();
				if (boardType == 2) {
					printf("Field Switch Board Configuration Over Ethernet\n");
					rv = SES_InitializePorts(6, portConfigurationFieldSwitch);
				}
				else if (boardType == 1) {
					if (numPorts == 6) {
						printf("ADIN6310 Configuration Over Ethernet\n");
						rv = SES_InitializePorts(numPorts, portConfiguration6310);
					}
					else {
						printf("ADIN3310 Configuration Over Ethernet\n");
						rv = SES_InitializePorts(numPorts, portConfiguration3310);
					}
				}

			}
		}
	}
	
#else 
	/*
	*SES Configuration Over Ethernet
	*/
	/*Host MAC address connected to SES*/
	uint8_t hostMac[6] = HOST_MAC;

	SES_driverFunctions_t driverFunctions = {
		.init_p = SES_PORT_ETH_Init,
		.release_p = SES_PORT_ETH_Release,
		.sendMessage_p = SES_PORT_ETH_SendMessage,
		.updateFilter_p = SES_PORT_ETH_UpdateFilter
	};
	
	rv = SES_Init();
	if (rv == SES_PORT_OK) {
		rv = SES_AddHwInterface(hostMac, &driverFunctions, &interfaceId);
		if (rv == SES_PORT_OK) {
			rv = SES_AddDevice(interfaceId, sesPrimaryMac, &deviceId);
			if (rv == SES_PORT_OK) {
				numPorts = getPorts();
				if (boardType == 2) {
					printf("Field Switch Board Configuration Over Ethernet\n");
					rv = SES_InitializePorts(6, portConfigurationFieldSwitch);
				}
				else if (boardType == 1) {
					if(numPorts == 6) {
						printf("ADIN6310 Configuration Over Ethernet\n");
						rv = SES_InitializePorts(numPorts, portConfiguration6310);
					}else{
						printf("ADIN3310 Configuration Over Ethernet\n");
						rv = SES_InitializePorts(numPorts, portConfiguration3310);
					}
				}
			}
		}
	}

#endif
	return rv;
}

/*SES Configuration code*/
void sesGetAppInfo_Example() {

	SES_appInfo_t appInfo;
	printf("---------------------FIRMWARE DETAILS----------------------\n");
	SES_GetFirmwareInfo(&appInfo, sizeof(appInfo));
	printf("appInfoVersion :: %d\n", appInfo.appInfoVersion);
	printf("buildNumber :: %d\n", appInfo.buildNumber);
	printf("name :: %s\n", appInfo.name);
	printf("part Number :: %s\n", appInfo.partNum);
	printf("Version :: %s\n", appInfo.version);
	printf("-----------------------------------------------\n\n");

}

void sesProtocolInitializationConfig_h_Example(void) {

	int input;

	if (DEFAULT_SWITCH) {
		printf("Initializing the switch with default configurations !!\n");
		sesLldpInit_Example();
		sesSingleASPtpInstance_Example();
		sesMstpStackStart_Example();

	}

	/*HSR/PRP Initialization*/
	else if (HSR_PRP) {
		sesHsrPrp_Example();
	}

	else {

		/*Time Syncronization Example*/
		if (TIME_SYNC) {
			sesTimeSync_Example();

		}
		/*Schedule Traffic Example*/
		if (SCHEDULED_TRAFFIC) {
			sesScheduledTrafficGuardBand_Example();
		}
		/*Frame Preemption Example*/
		if (FRAME_PREEMPTION) {
			sesSetPreemptionConfigurationStructure_Example();
		}
		/*Send List Example*/
		if (SENDLIST) {
			sesSendlist_Example();
		}
		/*FRER Example*/
		if (FRER) {
			sesFrer_Example();
		}
		/*PSFP Example*/
		if (PSFP) {
			sesPsfp_Example();
		}

		/*MRP Example*/
		if (MRP) {
			sesMrp_Example();
		}

		/*MSTP Example*/
		if (MSTP) {
			sesMultipleMsti_Example();
		}

	}

	/*Static Entry Installation*/

	/*Event Example*/
	if (EVENT) {
		sesEvent_Example();
	}

	/*LLDP Configuration*/
	if (LLDP_INIT) {
		sesLldpInit_Example();
	}

	/*Firmware Update Example*/
	if (FIRMWARE_UPDATE) {
		sesFirmwareUpdate_Example();
		Sleep(5000);
	}

	/*IGMP Configuration Example*/
	if (IGMP_SNOOPING) {
		sesIgmp_Example();
	}

	/*VLAN configuration Example*/
	if (VLAN_CONFIG) {
		sesVlan_Example();
	}

	/*Switch Example*/
	if (SWITCH_EXAMPLE) {
		sesSwitch_Example();
	}

	/*Layer 2 Rx/TX Example*/
	if (LAYER_2) {
		seslayer2_Example();
	}

	if (UPDATE_SOURCE_MAC) {
		sesUpdateMACAddress_Example();
	}

}

void sesProtocolInitialization_Example(int protoSel) {

	int input;
	int exampleSelection;
	int redundancyType = 0;

	switch (protoSel) {

	case 1:
		printf("Configuring ADINx310 in Default settings\n");
		
		if (sesLldpInit_Example() != SES_OK) {
			printf("Error initializing LLDP\n");
		}else
			printf("Initializing LLDP :: Success\n");
		
		if (sesSingleASPtpInstance_Example() != SES_OK) {
			printf("Error initializing Time Synchronization (AS2020)\n");
		}else
			printf("Initializing Time Synchronization (AS2020) :: Success\n");	
		
		if (sesMstpStackStart_Example() != SES_OK) {
			printf("Error initializing MSTP\n");
		}else
			printf("Initializing MSTP :: Success\n");

		while (1) {
			printf("\n");
			printf("*---------------- Switch Configuration options with default settings ------------- :: \n");
			printf("1: Read PTP Port Specific Parameters \n");
			printf("2: Read CMLDS Specific Parameters  \n");
			printf("3: Installing Static Entry \n");
			printf("4: Read Port Statistics \n");
			printf("5: Read Dynamic Table\n");
			printf("9: Exit\n");
			scanf("%d", &input);
			printf("Option Entered ::%d\n", input);
			
			if(input == 9) {
				return;
			}

			switch (input) {
				case 1:
					sesGetPtpParameters_Example(1);
					break;
				case 2:
					sesGetPtpParameters_Example(2);
					break;
				case 3:
					sesInstallStaticEntry_Example();
					break;
				case 4:
					sesGetStatistics_Example();
					break;
				case 5:
					sesReadDynamicTable_Example();
					break;
				default:
					printf("Invalid option entered\n");
					break;
			}
			
		}

	case 2:

		int32_t PortC = 0;

		printf("Redundancy Protocol initialization \n");
		printf("Select Redundancy Protocol:\n 1: PRP\n 2: PRP Redbox\n 3: HSR\n 4: HSR Redbox\n");

		scanf("%d", &input);
		redundancyType = input;
		switch (input) {

		case 1:
			printf("Initializing PRP :; %d \n", sesPrpStart_Example(PortC));
			break;
		case 2:
			printf("Initializing PRP Redbox :: %d\n", sesPrpRedboxStart_Example(PortC));
			break;

		case 3:
			printf("Initializing HSR :: %d\n", sesHsrStart_Example(PortC));
			break;

		case 4:
			printf("Initializing HSR Redbox :: %d\n", sesHsrRedboxStart_Example(PortC));
			break;

		default:
			printf("Invalid option entered\n");
			break;
		}

		while (1) {
			printf("\n");
			printf("*---------------- Switch Configuration options with HSR/PRP ------------- :: \n");
			printf("1: Read Node Entries \n");
			printf("2: Read Port Statistics \n");
			printf("3: Installing Static Entry \n");
			if (redundancyType == 3) {
				printf("4: PTP examples with HSR\n");
			}
			else if (redundancyType == 1) {
				printf("5: PTP example with PRP\n");
			}
			printf("9: Exit\n");
			scanf("%d", &input);
			printf("Option Entered ::%d\n", input);

			if (input == 9) {
				return;
			}

			switch(input) {
				case 1:
					checkRedundancyNodeType_Example();
					break;
				case 2:
					sesGetStatistics_Example();
					break;
				case 3:
					sesInstallStaticEntry_Example();
					break;
				case 4:
					if (redundancyType != 3) {
						printf("PTP examples are available only for HSR, not Redbox modes.\n");
						break;
					}

					printf("Select HSR PTP example:\n");
					printf("1: PIP L3E2E Hybrid Clock (TC+OC)\n");
					printf("2: PIP L2P2P Hybrid Clock (TC+OC)\n");
					printf("3: PIP L3E2E Hybrid Clock (TC+BC)\n");
					printf("4: PIP L2P2P Hybrid Clock (TC+BC)\n");
					printf("5: PIP L3E2E Transparent Clock\n");
					printf("6: PIP L2P2P Transparent Clock\n");
					printf("7: PUP Hybrid Clock (TC+OC)\n");
					printf("8: PUP Hybrid Clock (TC+BC)\n");
					printf("9: Back\n");
					printf("Option Entered :: ");
					if (scanf("%d", &exampleSelection) != 1) {
						printf("Invalid option entered\n");
						break;
					}

					switch (exampleSelection) {
					case 1:
						Ses_doublyAttachedTransparentandOrdinaryClock_HSR();
						break;
					case 2:
						Ses_doublyAttachedTransparentandOrdinaryClock_P2P_HSR();
						break;
					case 3:
						Ses_doublyAttachedTransparentBoundaryClock_HSR();
						break;
					case 4:
						Ses_doublyAttachedTransparentBoundaryClock_P2P_HSR();
						break;
					case 5:
						Ses_doublyAttachedTransparentClock_HSR();
						break;
					case 6:
						Ses_doublyAttachedTransparentClock_P2P_HSR();
						break;
					case 7:
						sesPowerUtilityProfile_TC_OC_Example();
						break;
					case 8:
						sesPowerUtilityProfile_TC_BC_Example();
						break;
					case 9:
						break;
					default:
						printf("Invalid option entered\n");
						break;
					}
					break;
				case 5:
					if (redundancyType == 1) {
						Ses_DoublyAttachedOrdinaryClock_PRP();
					}
					else {
						printf("PTP examples are available only for PRP, not Redbox modes.\n");
					}
					break;
				default:
					printf("Invalid option entered\n");
					break;
			}

		}
	
	
case 3: 
	printf("Configuring the Switch as per configuration.h\n");
	sesProtocolInitializationConfig_h_Example();
	break;

default:
		printf("ERROR: Wrong input, please check SES_configuration.h!!!\n");
		break;

	}

}
