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
int32_t xTS_PacketHeader::Parse(const uint8_t* PacketBuffer)
{
  uint32_t header = (PacketBuffer[0] << 24 | PacketBuffer[1] << 16 | PacketBuffer[2] << 8 | PacketBuffer[3]);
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
  printf("TS: SB=%u E=%u S=%u P=%u PID=%4u TSC=%u AFC=%u CC=%2u", m_SB, m_E, m_S, m_P, m_PID, m_TSC, m_AFC, m_CC);
}

//=============================================================================================================================================================================

/// @brief Reset - reset all TS packet header fields
void xTS_AdaptationField::Reset()
{
  m_AdaptationFieldControl = 0;
  m_AFL = 0;
  m_DC = 0;
  m_RA = 0;
  m_SP = 0;
  m_PR = 0;
  m_OR = 0;
  m_SF = 0;
  m_TP = 0;
  m_EX = 0;

  m_PCR = 0;
  m_OPCR = 0;
  m_SpliceCountDown = 0;
  m_TransportPrivateDataLength = 0;
  m_TransportPrivateData = 0;
  m_AdaptationExtension = 0;
}
/**
@brief Parse adaptation field
@param PacketBuffer is pointer to buffer containing TS packet
@param AdaptationFieldControl is value of Adaptation Field Control field of
corresponding TS packet header
@return Number of parsed bytes (length of AF or -1 on failure)
*/
int32_t xTS_AdaptationField::Parse(const uint8_t* PacketBuffer)
{
//parsing
  m_AFL = PacketBuffer[4];
  if (m_AFL > 0)
  {
    uint8_t AFFlags = PacketBuffer[5];
    m_DC = (AFFlags >> 7) & 1;
    m_RA = (AFFlags >> 6) & 1;
    m_SP = (AFFlags >> 5) & 1;
    m_PR = (AFFlags >> 4) & 1;
    m_OR = (AFFlags >> 3) & 1;
    m_SF = (AFFlags >> 2) & 1;
    m_TP = (AFFlags >> 1) & 1;
    m_EX = (AFFlags >> 0) & 1;
    
    uint8_t offset = 6; 
    if (m_PR)
    {
      uint64_t PCR = ((uint64_t)PacketBuffer[offset] << 40) |
      ((uint64_t)PacketBuffer[offset + 1] << 32) |
      ((uint64_t)PacketBuffer[offset + 2] << 24) | 
      ((uint64_t)PacketBuffer[offset + 3] << 16) |
      ((uint64_t)PacketBuffer[offset + 4] << 8) | 
      ((uint64_t)PacketBuffer[offset + 5]);

      uint64_t PCR_base = (PCR >> 15) & 0x1FFFFFFFF;
      uint64_t PCR_ext = (PCR >> 4) & 0x1FF;
      m_PCR = PCR_base * 300 + PCR_ext; 

      offset += 6;
    }
    if (m_OR)
    {
      uint64_t OPCR = ((uint64_t)PacketBuffer[offset] << 40) |
      ((uint64_t)PacketBuffer[offset + 1] << 32) |
      ((uint64_t)PacketBuffer[offset + 2] << 24) | 
      ((uint64_t)PacketBuffer[offset + 3] << 16) |
      ((uint64_t)PacketBuffer[offset + 4] << 8) | 
      ((uint64_t)PacketBuffer[offset + 5]);

      uint64_t OPCR_base = (OPCR >> 15) & 0x1FFFFFFFF;
      uint64_t OPCR_ext = (OPCR >> 4) & 0x1FF;
      m_PCR = OPCR_base * 300 + OPCR_ext; 

      offset += 6;
    }
    if (m_SF) {
      m_SpliceCountDown = PacketBuffer[offset];
      offset += 1;
    }
    if (m_TP) {
      m_TransportPrivateDataLength = PacketBuffer[offset];
      offset += 1;
    }
  }


  return 1;
}
/// @brief Print all TS packet header fields
void xTS_AdaptationField::Print() const
{
  printf("AF: AFL=%3u, DC=%u, RA=%u, SP=%u, PR=%u, OR=%u, SF=%u, TP=%u, EX=%u", m_AFL, m_DC, m_RA, m_SP, m_PR, m_OR, m_SF, m_TP, m_EX);
}
void xTS_AdaptationField::PrintOptional() const
{
  printf("AF_optional: PCR=%u, OPCR=%u", m_PCR, m_OPCR);
}

//=============================================================================================================================================================================

