#ifndef JP_FIELDS_H
#define JP_FIELDS_H

typedef unsigned char Byte;
#define END 0xff
#define RIVAL_NAME_OFFSET 0x3a4c
#define PLAYER_GENDER_OFFSET 8

Byte *StringCopy(Byte *dest, const Byte *src);
Byte *StringCopy_Nickname(Byte *dest, const Byte *src);
Byte *StringGet_Nickname(Byte *name);
Byte *StringCopy_PlayerName(Byte *dest, const Byte *src);
Byte *StringFill(Byte *out, Byte fill, unsigned short count);
Byte *StringCopyPadded(Byte *out, const Byte *in, Byte fill, unsigned short minimum);
const Byte *GetExpandedPlaceholder(unsigned int id);
Byte *StringExpandPlaceholders(Byte *out, const Byte *in);
void DynamicPlaceholderTextUtil_Reset(void);
void DynamicPlaceholderTextUtil_SetPlaceholderPtr(Byte id, const Byte *value);
Byte *DynamicPlaceholderTextUtil_ExpandPlaceholders(Byte *out, const Byte *in);
const Byte *DynamicPlaceholderTextUtil_GetPlaceholderPtr(Byte id);

#endif
