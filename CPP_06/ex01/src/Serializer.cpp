#include "Serializer.hpp"

Serializer::Serializer()
{}

Serializer::Serializer(const Serializer &other)
{
	(void)other;
}

Serializer&	Serializer::operator=(const Serializer &other)
{
	(void)other;
	return *this;
}

Serializer::~Serializer()
{}

uintptr_t	Serializer::serialize(Data* ptr) {
	uint32_t	message_size = static_cast<uint32_t>(ptr->message.size());
	uint32_t	sender_size = static_cast<uint32_t>(ptr->sender.size());
	uint32_t	tot_size = (sizeof(uint32_t) * 3) + message_size + sender_size;

	char *buff = new char[tot_size];
	char *curr = buff;

	std::memcpy(curr, &(ptr->id), sizeof(uint32_t));
	curr += sizeof(uint32_t);

	std::memcpy(curr, &sender_size, sizeof(uint32_t));
	curr += sizeof(uint32_t);
	std::memcpy(curr, ptr->sender.data(), sender_size);
	curr += sender_size;

	std::memcpy(curr, &message_size, sizeof(uint32_t));
	curr += sizeof(uint32_t);
	std::memcpy(curr, ptr->message.data(), message_size);
	curr += message_size;
	return reinterpret_cast<uintptr_t>(buff);
}

Data	*Serializer::deserialize(uintptr_t raw) {
	Data	*res = new Data;
	char	*content = reinterpret_cast<char *>(raw);
	
	std::memcpy(&(res->id), content, sizeof(uint32_t));
	content += sizeof(uint32_t);

	uint32_t	sender_size;
	std::memcpy(&sender_size, content, sizeof(uint32_t));
	content += sizeof(uint32_t);

	res->sender.resize(sender_size);
	std::memcpy(&(res->sender[0]), content, sender_size);
	content += sender_size;

	uint32_t	message_size;
	std::memcpy(&message_size, content, sizeof(uint32_t));
	content += sizeof(uint32_t);

	res->message.resize(message_size);
	std::memcpy(&(res->message[0]), content, message_size);

	delete[] reinterpret_cast<char *>(raw);
	return res;
}