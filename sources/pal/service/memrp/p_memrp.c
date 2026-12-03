/**
 * @file p_memrp.c
 * @author Shang Huang
 * @brief Implementation of PAL Memory Reporter for UEDP project
 * @version 0.1
 * @date 2026-04-30
 * @copyright MIT License
 */

#include <stdio.h>
#include "uedp_core.h"
#include "p_memrp.h"
#include "uedp_msg.h"
#include "uedp_itnlog.h"
#include "pal_core.h"

#define P_MEMRP_LOG_MAX_LEN  (48u)

/**
 * @brief Buffer tĩnh giữ chuỗi báo cáo cho từng loại Pool, itnlog chỉ lưu con trỏ nên chuỗi phải tồn tại đến khi dump
 */
sta char memrp_log_buf[UEDP_MSG_TYPE_ISR + 1][P_MEMRP_LOG_MAX_LEN];

void p_memrp_report(p_memrp_info_t* info) {
  if (info == NULL) {
    return; // Nếu thông tin không hợp lệ, không thực hiện báo cáo
  }

  internal_uedp_msg_pool_get_info(info->type, info);

  if ((unsigned)info->type > UEDP_MSG_TYPE_ISR) {
    return;
  }

  char* buf = memrp_log_buf[info->type];
  snprintf(
    buf, P_MEMRP_LOG_MAX_LEN, "%s used=%u max=%u total=%u",
    info->name, (unsigned)info->used, (unsigned)info->max_used, (unsigned)info->total
  );
  uedp_itnlog_log(pal_sys_get_tick(), ITNLOG_LEVEL_INFO, ITNLOG_TAG_PAL, buf);
}

void p_memrp_set_output(uedp_itnlog_output_func_t output_fn) {
  if (output_fn == NULL) {
    return; // Nếu hàm callback không hợp lệ, không thực hiện thiết lập
  }
  uedp_itnlog_set_output(output_fn);
}
