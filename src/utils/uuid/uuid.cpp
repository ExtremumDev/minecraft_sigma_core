#include <crypto++/md5.h>
#include <crypto++/hex.h>

#include <string>


void get_player_uuid(const char *player_name)
{
    CryptoPP::MD5 hash;

    

    CryptoPP::StringSource(
        ,
        true,
        new CryptoPP::HashFilter(
            hash,
            new CryptoPP::HexEncoder(
                new CryptoPP::StringSink(digest)
            )
        )
    );
}