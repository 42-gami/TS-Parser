#include "tsTransportStream.h"

//=============================================================================================================================================================================
// xTS_PacketHeader
//=============================================================================================================================================================================


/// @brief Reset - reset all TS packet header fields
void xTS_PacketHeader::Reset()
{
  m_SB = 0;
  m_E = 0;
  m_S = 0;
  m_P = 0;
  m_PID = 0;
  m_TSC = 0;
  m_AFC = 0;
  m_CC = 0;
}

/**
  @brief Parse all TS packet header fields
  @param Input is pointer to buffer containing TS packet
  @return Number of parsed bytes (4 on success, -1 on failure) 
 */
int32_t xTS_PacketHeader::Parse(const uint8_t* Input)
{
  uint32_t header = (Input[0] << 24 | Input[1] << 16 | Input[2] << 8 | Input[3]);
  m_SB = (header >> 24);
  m_E = (header >> 23) & 0b00000001;
  m_S = (header >> 22) & 0b00000001;
  m_P = (header >> 21) & 0b00000001;
  m_PID = (header >> 8) & 0b0001111111111111;
  m_TSC = (header >> 6) & 0b00000011;
  m_AFC = (header >> 4) & 0b00000011;
  m_CC = (header) & 0b00001111;


  return 4;
}

/// @brief Print all TS packet header fields
void xTS_PacketHeader::Print() const
{
  printf("TS: SB=%u E=%u S=%u P=%u PID=%u TSC=%u AF=%u CC=%u", m_SB, m_E, m_S, m_P, m_PID, m_TSC, m_AFC, m_CC);
}

/// @brief Reset - reset all TS packet header fields
void xTS_AdaptationField::Reset()
{
//reset
}
/**
@brief Parse adaptation field
@param PacketBuffer is pointer to buffer containing TS packet
@param AdaptationFieldControl is value of Adaptation Field Control field of
corresponding TS packet header
@return Number of parsed bytes (length of AF or -1 on failure)
*/
int32_t xTS_AdaptationField::Parse(const uint8_t* PacketBuffer, uint8_t
AdaptationFieldControl)
{
//parsing
}
/// @brief Print all TS packet header fields
void xTS_AdaptationField::Print() const
{
//print print print
}

//=============================================================================================================================================================================
