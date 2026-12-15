#pragma once

// FEngine object types: FEMinNode / FEMinList / FENode / FEObject / FEGroup / FEString / FEImage

#pragma pack(push, 1)

struct FEMinNode
{
	void* vtable; // 0x0000
	FEMinNode* next; // 0x0004
	FEMinNode* prev; // 0x0008
};
static_assert(sizeof(FEMinNode) == 0xC, "FEMinNode size");
static_assert(offsetof(FEMinNode, vtable) == 0x0, "FEMinNode::vtable");
static_assert(offsetof(FEMinNode, next) == 0x4, "FEMinNode::next");
static_assert(offsetof(FEMinNode, prev) == 0x8, "FEMinNode::prev");

struct FEMinList
{
	void* vtable; // 0x0000
	unsigned int numElements; // 0x0004
	FEMinNode* head; // 0x0008
	FEMinNode* tail; // 0x000C
};
static_assert(sizeof(FEMinList) == 0x10, "FEMinList size");
static_assert(offsetof(FEMinList, vtable) == 0x0, "FEMinList::vtable");
static_assert(offsetof(FEMinList, numElements) == 0x4, "FEMinList::numElements");
static_assert(offsetof(FEMinList, head) == 0x8, "FEMinList::head");
static_assert(offsetof(FEMinList, tail) == 0xC, "FEMinList::tail");

struct FENode : FEMinNode
{
	char* name; // 0x000C
	unsigned int nameHash; // 0x0010
};
static_assert(sizeof(FENode) == 0x14, "FENode size");
static_assert(offsetof(FENode, name) == 0xC, "FENode::name");
static_assert(offsetof(FENode, nameHash) == 0x10, "FENode::nameHash");

struct FEObject : FEMinNode
{
	unsigned int GUID; // 0x000C
	unsigned int NameHash; // 0x0010
	char* pName; // 0x0014
	int Type; // 0x0018 FEObjType
	unsigned int Flags; // 0x001C
	unsigned short RenderContext; // 0x0020
	unsigned short ResourceIndex; // 0x0022
	unsigned int Handle; // 0x0024
	unsigned int UserParam; // 0x0028
	unsigned char* pData; // 0x002C
	unsigned int DataSize; // 0x0030
	FEMinList Responses; // 0x0034
	FEMinList Scripts; // 0x0044
	FEScript* pCurrentScript; // 0x0054
	FERenderObject* Cached; // 0x0058
};
static_assert(sizeof(FEObject) == 0x5C, "FEObject size");
static_assert(offsetof(FEObject, GUID) == 0xC, "FEObject::GUID");
static_assert(offsetof(FEObject, NameHash) == 0x10, "FEObject::NameHash");
static_assert(offsetof(FEObject, pName) == 0x14, "FEObject::pName");
static_assert(offsetof(FEObject, Type) == 0x18, "FEObject::Type");
static_assert(offsetof(FEObject, Flags) == 0x1C, "FEObject::Flags");
static_assert(offsetof(FEObject, RenderContext) == 0x20, "FEObject::RenderContext");
static_assert(offsetof(FEObject, ResourceIndex) == 0x22, "FEObject::ResourceIndex");
static_assert(offsetof(FEObject, Handle) == 0x24, "FEObject::Handle");
static_assert(offsetof(FEObject, UserParam) == 0x28, "FEObject::UserParam");
static_assert(offsetof(FEObject, pData) == 0x2C, "FEObject::pData");
static_assert(offsetof(FEObject, DataSize) == 0x30, "FEObject::DataSize");
static_assert(offsetof(FEObject, Responses) == 0x34, "FEObject::Responses");
static_assert(offsetof(FEObject, Scripts) == 0x44, "FEObject::Scripts");
static_assert(offsetof(FEObject, pCurrentScript) == 0x54, "FEObject::pCurrentScript");
static_assert(offsetof(FEObject, Cached) == 0x58, "FEObject::Cached");

struct FEGroup : FEObject
{
	FEMinList Children; // 0x005C
};
static_assert(sizeof(FEGroup) == 0x6C, "FEGroup size");
static_assert(offsetof(FEGroup, Children) == 0x5C, "FEGroup::Children");

struct FEWideString
{
	short* mpsString; // 0x0000
	unsigned int mulBufferLength; // 0x0004
};
static_assert(sizeof(FEWideString) == 0x8, "FEWideString size");
static_assert(offsetof(FEWideString, mpsString) == 0x0, "FEWideString::mpsString");
static_assert(offsetof(FEWideString, mulBufferLength) == 0x4, "FEWideString::mulBufferLength");

struct FEString : FEObject
{
	char* pLabelName; // 0x005C
	unsigned int LabelHash; // 0x0060
	FEWideString string; // 0x0064
	unsigned int Format; // 0x006C
	int Leading; // 0x0070
	unsigned int MaxWidth; // 0x0074
};
static_assert(sizeof(FEString) == 0x78, "FEString size");
static_assert(offsetof(FEString, pLabelName) == 0x5C, "FEString::pLabelName");
static_assert(offsetof(FEString, LabelHash) == 0x60, "FEString::LabelHash");
static_assert(offsetof(FEString, string) == 0x64, "FEString::string");
static_assert(offsetof(FEString, Format) == 0x6C, "FEString::Format");
static_assert(offsetof(FEString, Leading) == 0x70, "FEString::Leading");
static_assert(offsetof(FEString, MaxWidth) == 0x74, "FEString::MaxWidth");

struct FEImage : FEObject
{
	unsigned int ImageFlags; // 0x005C
};
static_assert(sizeof(FEImage) == 0x60, "FEImage size");
static_assert(offsetof(FEImage, ImageFlags) == 0x5C, "FEImage::ImageFlags");

#pragma pack(pop)
