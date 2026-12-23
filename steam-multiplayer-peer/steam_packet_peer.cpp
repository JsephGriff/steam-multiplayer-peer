#include "steam_packet_peer.h"

void SteamPacketPeer::_bind_methods() {
}

SteamPacketPeer::SteamPacketPeer() {
}

SteamPacketPeer::SteamPacketPeer(const void *p_buffer, uint32_t p_buffer_size, int transferMode, int p_transfer_channel) {
	ERR_FAIL_COND_MSG(p_buffer_size > MAX_STEAM_PACKET_SIZE, vformat("Error: Tried to send a packet larger than MAX_STEAM_PACKET_SIZE: %d", p_buffer_size));
	set_data(p_buffer, p_buffer_size);
	this->transfer_mode = transferMode;
	this->transfer_channel = p_transfer_channel;
}

void SteamPacketPeer::set_data(const void *p_buffer, uint32_t p_buffer_size) {
	// resize() alone rounds the capacity up to a power of two.
	data.reserve(p_buffer_size);
	data.resize(p_buffer_size);
	if (p_buffer_size > 0) {
		memcpy(data.ptr(), p_buffer, p_buffer_size);
	}
	size = p_buffer_size;
}