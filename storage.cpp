#include "storage.h"

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#define LV_FS_LETTER 'S'
#define XPT2046_CS 25 

static void * fs_open(lv_fs_drv_t * drv,
                      const char * path,
                      lv_fs_mode_t mode);

static lv_fs_res_t fs_close(lv_fs_drv_t * drv,
                            void * file_p);

static lv_fs_res_t fs_read(lv_fs_drv_t * drv,
                           void * file_p,
                           void * buf,
                           uint32_t btr,
                           uint32_t * br);

static lv_fs_res_t fs_write(lv_fs_drv_t * drv,
                            void * file_p,
                            const void * buf,
                            uint32_t btw,
                            uint32_t * bw);

static lv_fs_res_t fs_seek(lv_fs_drv_t * drv,
                           void * file_p,
                           uint32_t pos,
                           lv_fs_whence_t whence);

static lv_fs_res_t fs_tell(lv_fs_drv_t * drv,
                           void * file_p,
                           uint32_t * pos);

static lv_fs_drv_t fs_drv;

bool lvgl_sd_fs_init()
{
   

    lv_fs_drv_init(&fs_drv);

    fs_drv.letter = LV_FS_LETTER;

    fs_drv.open_cb  = fs_open;
    fs_drv.close_cb = fs_close;
    fs_drv.read_cb  = fs_read;
    fs_drv.write_cb = fs_write;
    fs_drv.seek_cb  = fs_seek;
    fs_drv.tell_cb  = fs_tell;

    lv_fs_drv_register(&fs_drv);

    return true;
}

static void * fs_open(lv_fs_drv_t * drv,
                      const char * path,
                      lv_fs_mode_t mode)
{
    digitalWrite(XPT2046_CS, HIGH);
    Serial.println("===== fs_open called =====");
    Serial.printf("path='%s'\n", path);
    Serial.printf("mode=%d\n", mode);

    String fullPath;

    if(path[0] != '/')
        fullPath = "/" + String(path);
    else
        fullPath = String(path);

    Serial.printf("SD path='%s'\n", fullPath.c_str());
    

    File *file = new File;

    if(mode & LV_FS_MODE_WR)
    {
        Serial.println("Opening FILE_WRITE");
        *file = SD.open(fullPath.c_str(), FILE_WRITE);
    }
    else
    {
        Serial.println("Opening FILE_READ");
        *file = SD.open(fullPath.c_str(), FILE_READ);
    }

    if(!(*file))
    {
        Serial.println("SD.open FAILED");
        delete file;
        return nullptr;
    }

    Serial.println("SD.open SUCCESS");

    return file;
}
static lv_fs_res_t fs_close(lv_fs_drv_t * drv,
                            void * file_p)
{

    (void)drv;

    File * file = (File *)file_p;

    file->close();
    delete file;

    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_read(lv_fs_drv_t * drv,
                           void * file_p,
                           void * buf,
                           uint32_t btr,
                           uint32_t * br)
{
    (void)drv;

    File * file = (File *)file_p;

    *br = file->read((uint8_t*)buf, btr);

    
    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_write(lv_fs_drv_t * drv,
                            void * file_p,
                            const void * buf,
                            uint32_t btw,
                            uint32_t * bw)
{
    (void)drv;

    File * file = (File *)file_p;

    *bw = file->write((const uint8_t*)buf, btw);

    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_seek(lv_fs_drv_t * drv,
                           void * file_p,
                           uint32_t pos,
                           lv_fs_whence_t whence)
{
    
    (void)drv;

    File * file = (File *)file_p;

    uint32_t target;

    switch(whence)
    {
        case LV_FS_SEEK_SET:
            target = pos;
            break;

        case LV_FS_SEEK_CUR:
            target = file->position() + pos;
            break;

        case LV_FS_SEEK_END:
            target = file->size() + pos;
            break;

        default:
            return LV_FS_RES_UNKNOWN;
    }

    file->seek(target);


    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_tell(lv_fs_drv_t * drv,
                           void * file_p,
                           uint32_t * pos)
{
    
    (void)drv;

    File * file = (File *)file_p;

    *pos = file->position();

    
    return LV_FS_RES_OK;
}