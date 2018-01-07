/*
 * Utils.c
 *
 *  Created on: Dec 12, 2017
 *      Author: Raghu
 */

#include "SysInit.h"

typedef union uwb {
    uint32_t w;
    uint8_t b[4];
} MD5union;

typedef uint32_t DigestArray[4];

uint32_t func0( uint32_t abcd[] ){
    return ( abcd[1] & abcd[2]) | (~abcd[1] & abcd[3]);}

uint32_t func1( uint32_t abcd[] ){
    return ( abcd[3] & abcd[1]) | (~abcd[3] & abcd[2]);}

uint32_t func2( uint32_t abcd[] ){
    return  abcd[1] ^ abcd[2] ^ abcd[3];}

uint32_t func3( uint32_t abcd[] ){
    return abcd[2] ^ (abcd[1] |~ abcd[3]);}

typedef uint32_t (*DgstFctn)(uint32_t a[]);

/*Use binary integer part of the sines of integers (Radians) as constants*/
/*or*/
/* Hardcode the below table but i want generic code that why coded it
using calcuate table function */
const uint32_t k[64] =
		{ 	0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
			0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
			0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
			0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
			0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
			0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
			0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
			0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
			0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
			0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
			0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
			0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
			0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
			0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
			0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
			0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391 };

uint32_t rol( uint32_t r, int8_t N )
{
	uint32_t  mask1 = (1<<N) -1;
    return ((r>>(32-N)) & mask1) | ((r<<N) & ~mask1);
}


uint32_t *md5( const char *msg, int mlen)
{
    /*Initialize Digest Array as A , B, C, D */
    static DigestArray h0 = { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476 };
    static DgstFctn ff[] = { &func0, &func1, &func2, &func3 };
    static int8_t M[] = { 1, 5, 3, 7 };
    static int8_t O[] = { 0, 1, 5, 0 };
    static int8_t rot0[] = { 7,12,17,22};
    static int8_t rot1[] = { 5, 9,14,20};
    static int8_t rot2[] = { 4,11,16,23};
    static int8_t rot3[] = { 6,10,15,21};
    static int8_t *rots[] = {rot0, rot1, rot2, rot3 };

    static DigestArray h;
    DigestArray abcd;
    DgstFctn fctn;
    int8_t m, o, g;
    uint32_t f;
    int8_t *rotn;
    union {
    	uint32_t w[16];
        int8_t   b[64];
    }mm;
    int os = 0;
    int grp, grps, q, p;
    uint8_t *msg2;

     for (q=0; q<4; q++) h[q] = h0[q];   // initialize

    {
        grps  = 1 + (mlen+8)/64;
        msg2 = malloc( 64*grps);
        memcpy( msg2, msg, mlen);
        msg2[mlen] = (uint8_t)0x80;
        q = mlen + 1;
        while (q < 64*grps){ msg2[q] = 0; q++ ; }
        {
            MD5union u;
            u.w = 8*mlen;
            q -= 8;
            memcpy(msg2+q, &u.w, 4 );
        }
    }

    for (grp=0; grp<grps; grp++)
    {
        memcpy( mm.b, msg2+os, 64);
        for(q=0;q<4;q++) abcd[q] = h[q];
        for (p = 0; p<4; p++) {
            fctn = ff[p];
            rotn = rots[p];
            m = M[p]; o= O[p];
            for (q=0; q<16; q++) {
                g = (m*q + o) % 16;
                f = abcd[1] + rol( abcd[0]+ fctn(abcd) + k[q+16*p] + mm.w[g], rotn[q%4]);

                abcd[0] = abcd[3];
                abcd[3] = abcd[2];
                abcd[2] = abcd[1];
                abcd[1] = f;
            }
        }
        for (p=0; p<4; p++)
            h[p] += abcd[p];
        os += 64;
    }
    return h;
}

void MD5Calculate( const char *pass, char *MD5Key )
{
	int j,k;
    uint32_t *d = md5(pass, strlen(pass));
    MD5union u;
    for (j=0;j<4; j++){
        u.w = d[j];
        for (k=0;k<4;k++) sprintf((MD5Key+8*j+2*k),"%02x",u.b[k]);
    }
//    sprintf(MD5Key,"%08x%08x%08x%08x",d[0],d[1],d[2],d[3]);
}

int StringSize(uint8_t *StrBuf)
{
	int i=0;
	while((StrBuf[i]!=0)&&(StrBuf[i]!=0xff))
		i++;
	return i;
}

/*  Function to Object value from JSON string
 * 		Inputs : json - json string
 * 				tok - pointer to token list
 * 				name	- pointer to the object name
 * 				value	- pointer to the object value to store
 * 				cnt		- total number of tokens available
 * 		Output : returns integer if success returns 0
 * 		        if the name of object is not found returns -1
 *
 *
 */
int jsonget(const char *json, jsmntok_t *tok, const char *name, char *value, int cnt)
{
	int i;
	for(i= 0;i<cnt;i++)
	{
		if ((tok+i)->type != JSMN_STRING)
			continue;
		else if( (int) strlen(name) != ((tok+i)->end - (tok+i)->start))
			continue;
		else if(strncmp(json + (tok+i)->start, name, ((tok+i)->end - (tok+i)->start)) != 0)
			continue;
		else
		{
			strncpy(value, json+(tok+i+1)->start,((tok+i+1)->end - (tok+i+1)->start));
			*(value+((tok+i+1)->end - (tok+i+1)->start)) = 0;	//end of string
			return 0;
		}
	}

	return -1; //if object name not found return -1
}


