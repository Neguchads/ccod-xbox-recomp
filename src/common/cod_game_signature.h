// SPDX-License-Identifier: MIT
// Adapted from Havenkeeper, 91c26185e251568bfda05a3f4426335494fa1a67.
// See LICENSES/Havenkeeper-MIT.txt.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

// Independently implemented SHA-256 identity guard. Only digests are shipped;
// original instruction/data bytes are read from the user's local game image.
namespace cod_game_signature {
inline uint32_t Rotate(uint32_t v,unsigned n) noexcept {return (v>>n)|(v<<(32-n));}
inline bool Matches(const void* data,size_t size,const char* expected) noexcept {
    if((!data&&size)||!expected||size>4096)return false;
    constexpr uint32_t k[]{
      0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
      0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
      0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
      0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
      0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
      0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
      0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
      0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    uint32_t h[]{0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    const auto* bytes=static_cast<const uint8_t*>(data);
    const size_t total=((size+9+63)/64)*64;
    for(size_t block=0;block<total;block+=64){
        uint32_t w[64]{};
        for(size_t i=0;i<64;++i){const size_t at=block+i;
            const uint8_t b=at<size?bytes[at]:at==size?0x80:at>=total-8?uint8_t((uint64_t(size)*8)>>((total-1-at)*8)):0;
            w[i/4]|=uint32_t(b)<<(24-(i%4)*8);
        }
        for(unsigned i=16;i<64;++i){const auto a=w[i-15],b=w[i-2];
            w[i]=w[i-16]+(Rotate(a,7)^Rotate(a,18)^(a>>3))+w[i-7]+(Rotate(b,17)^Rotate(b,19)^(b>>10));}
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],v=h[7];
        for(unsigned i=0;i<64;++i){const uint32_t t1=v+(Rotate(e,6)^Rotate(e,11)^Rotate(e,25))+((e&f)^(~e&g))+k[i]+w[i];
            const uint32_t t2=(Rotate(a,2)^Rotate(a,13)^Rotate(a,22))+((a&b)^(a&c)^(b&c));
            v=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=v;
    }
    constexpr char hex[]="0123456789abcdef";
    for(unsigned i=0;i<64;++i)if(expected[i]!=hex[(h[i/8]>>(28-(i%8)*4))&15])return false;
    return expected[64]=='\0';
}
template<size_t N>struct Signature {
    const char* digest;
    constexpr size_t size()const noexcept{return N;}
    bool Matches(const void* data)const noexcept{return cod_game_signature::Matches(data,N,digest);}
};
}
