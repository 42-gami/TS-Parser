#include "tsCommon.h"
#include "tsTransportStream.h"

//=============================================================================================================================================================================

int main(int argc, char *argv[ ], char *envp[ ])
{
  // TODO - open file
  // TODO - check if file if opened
  char filePath[] = "../example_new.ts";
  FILE* file = fopen(filePath, "rb");

  if (file == nullptr) {
    printf("Nie otwarto pliku.\n");
    return EXIT_FAILURE;
  }
  else {
    printf("Otworzono plik.\n");
  }

  xTS_PacketHeader    TS_PacketHeader;
  xTS_AdaptationField TS_AdaptationField;
  xPES_PacketHeader   PES_PacketHeader;

  int32_t TS_PacketId = 0;
  uint8_t BUFFER[188];


  while(!feof(file) && TS_PacketId != 300)
  {
    fread(BUFFER, sizeof(uint8_t), 188, file);
    
    TS_PacketHeader.Reset();
    TS_AdaptationField.Reset();

    TS_PacketHeader.Parse(&BUFFER[0]);
    
    if (TS_PacketHeader.hasAdaptationField())
    {
      TS_AdaptationField.Parse(&BUFFER[0]);
    }
    
    printf("%010d ", TS_PacketId);
    TS_PacketHeader.Print();
    printf(" ");
    if (TS_PacketHeader.hasAdaptationField())
    {
      TS_AdaptationField.Print();
      //printf(" Stuffing bytes: %u ", TS_AdaptationField.getNumStuffingBytes());
      //TS_AdaptationField.PrintOptional();
    }
    printf("\n");
    
    TS_PacketId++;
  }
  
  // TODO - close file

  return EXIT_SUCCESS;
}

//=============================================================================================================================================================================
