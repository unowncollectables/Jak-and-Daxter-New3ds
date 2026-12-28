/* Preserve legacy flat, dev-gate and bare inputs; then try the ISO-style
 * staging directory only for an ordinary generated chunk archive name. */
static FILE *str_open_chunk_file(const char *name)
{
    FILE *f=str_open_file(name);
    if(f)return f;
    const size_t len=strlen(name);
    if(len<5u||len>12u||memcmp(name+len-4u,".STR",4u))return NULL;
    for(size_t i=0;i<len-4u;++i){
        const unsigned char c=(unsigned char)name[i];
        if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_')) return NULL;
    }
    char path[33];
    const int n=snprintf(path,sizeof(path),"sdmc:/jak3ds/STR/%s",name);
    if(n<0||(size_t)n>=sizeof(path))return NULL;
    return fopen(path,"rb");
}
