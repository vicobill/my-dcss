#ifndef TILE_PAGE_H
#define TILE_PAGE_H

#include <vector>
#include <string>
#include <stdint.h>
using namespace std;

class tile;

class tile_page
{
public:
    tile_page();
    virtual ~tile_page();

    bool place_images();
    bool write_image(const char *filename);

    int find(const string &enumname) const;
    int find_ctg_start(const string &ctgname) const;
    int find_ctg_end(const string &ctgname) const;
    bool add_synonym(int idx, const string &syn);

    vector<tile*> m_tiles;
    vector<uint32_t> m_counts;
    vector<int> m_texcoords;
    vector<int> m_offsets;
    vector<uint32_t> m_probs;
    vector<uint32_t> m_base_tiles;
    vector<uint32_t> m_domino;

protected:
    int m_width;
    int m_height;
};

#endif
