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

  int32_t TS_PacketId = 0;
  uint8_t BUFFER[188];

  int i = 0;

  while(!feof(file) and i != 100)
  {
    // TODO - read from file
    fread(BUFFER, sizeof(uint8_t), 188, file);


    TS_PacketHeader.Reset();
    TS_PacketHeader.Parse(BUFFER);

    printf("%010d ", TS_PacketId);
    TS_PacketHeader.Print();
    printf("\n");

    TS_PacketId++;
    i++;
  }
  
  // TODO - close file

  return EXIT_SUCCESS;
}

//=============================================================================================================================================================================
