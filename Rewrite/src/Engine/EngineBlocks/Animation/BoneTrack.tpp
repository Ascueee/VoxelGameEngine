#include "BoneTrack.hpp"

template<typename Key>
int BoneTrack::GetKeyIndex(const std::vector<Key>& keys, float time){
    for(int i = 0; i < (int)keys.size() - 1; i++){
        if(time < keys[i + 1].time){
            return i;
        }
    }
    
    return (int)keys.size() - 2;
}