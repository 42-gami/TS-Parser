#include "tsCommon.h"
#include "tsTransportStream.h"

//=============================================================================================================================================================================

int main(int argc, char *argv[ ], char *envp[ ])
{
  char filePath[] = "../example_new.ts";
  FILE* file = fopen(filePath, "rb");

  uint8_t PIDToParse = 136;

  if (file == nullptr) {
    printf("Nie otwarto pliku.\n");
    return EXIT_FAILURE;
  }
  else {
    printf("Otworzono plik.\n");
  }

  xTS_PacketHeader    TS_PacketHeader;
  xTS_AdaptationField TS_AdaptationField;
  xPES_Assembler PES_Assembler;
  PES_Assembler.Init(PIDToParse);

  int32_t TS_PacketId = 0;
  uint8_t BUFFER[188];


  while(!feof(file))
  {
    fread(BUFFER, sizeof(uint8_t), 188, file);
    
    TS_PacketHeader.Reset();
    TS_AdaptationField.Reset();

    TS_PacketHeader.Parse(&BUFFER[0]);
    
    if (TS_PacketHeader.getPID() == PIDToParse && TS_PacketHeader.hasPayload()) {
      if (TS_PacketHeader.hasAdaptationField())
      {
        TS_AdaptationField.Parse(&BUFFER[0]);
      }


      printf("%010d ", TS_PacketId);
      TS_PacketHeader.Print();
      printf(" ");
      if (TS_PacketHeader.hasAdaptationField())
      {
        //TS_AdaptationField.Print();
        //printf(" Stuffing bytes: %u ", TS_AdaptationField.getNumStuffingBytes());
        //TS_AdaptationField.PrintOptional();
      }

      xPES_Assembler::eResult Result = PES_Assembler.AbsorbPacket(&BUFFER[0], &TS_PacketHeader, &TS_AdaptationField);
      switch(Result)
      {
        case xPES_Assembler::eResult::StreamPackedLost : printf("PcktLost "); break;
        case xPES_Assembler::eResult::AssemblingStarted : printf("Started "); PES_Assembler.PrintPESH(); break;
        case xPES_Assembler::eResult::AssemblingContinue: printf("Continue "); break;
        case xPES_Assembler::eResult::AssemblingFinished: printf("Finished "); printf("PES: Len=%d", PES_Assembler.getNumPacketBytes()); break;
        default: break;
      }
      printf("\n");

    }
    TS_PacketId++;
  }
  
  fclose(file);

  return EXIT_SUCCESS;
}

//=============================================================================================================================================================================
