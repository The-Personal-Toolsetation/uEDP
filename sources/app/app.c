//ANCHOR - Khai báo thư viện chuẩn
#include <stdint.h>
#include <stdbool.h>

//ANCHOR - Khai báo thư viện uEDP
#include "uedp_core.h"
#include "uedp_fcr.h"
#include "uedp_fsm.h"
#include "uedp_itnlog.h"
#include "uedp_msg.h"
#include "uedp_ocesvc.h"
#include "uedp_task.h"
#include "uedp_timer.h"
#include "uedp_fsm.h"

//ANCHOR - Khai báo thư viện hệ thống
#include "p_logdp.h"
#include "p_memrp.h"
#include "p_rprintf.h"

//ANCHOR - Khai báo thư viện app
#include "app_cfg.h"
#include "app_decl.h"

//ANCHOR - Biến debug số lượng các tác vụ đã được khởi tạo
uint32_t system_action_count = 0x0u;

//ANCHOR - Khai báo message queue cho các task
uedp_msg_t* tnorm_usr_msgq[UEDP_TASK_MSG_QUEUE_SIZE];
uedp_msg_t* tnorm_a_msgq[UEDP_TASK_MSG_QUEUE_SIZE];
uedp_msg_t* tnorm_b_msgq[UEDP_TASK_MSG_QUEUE_SIZE];
uedp_msg_t* tnorm_c_msgq[UEDP_TASK_MSG_QUEUE_SIZE];
uedp_msg_t* tnorm_d_msgq[UEDP_TASK_MSG_QUEUE_SIZE];
uedp_msg_t* tnorm_e_msgq[UEDP_TASK_MSG_QUEUE_SIZE];

//ANCHOR - Khai báo các biến toàn cục GDA
//NOTE - Sample `int x = 1;` or `char str[20] = "Hello";` or `float f = 3.14;`

//ANCHOR - Khai báo bảng task norm
task_norm_t app_task_table[] = {
  { TASK_NORM_USR, UEDP_TASK_PRI_LEVEL_8, UEDP_TASK_PRI_LEVEL_8, false, NULL, NULL, tnorm_usr_nhler, {0}, tnorm_usr_msgq },
  { TASK_NORM_A, UEDP_TASK_PRI_LEVEL_7, UEDP_TASK_PRI_LEVEL_7, false, NULL, NULL, tnorm_a_nhler, {0}, tnorm_a_msgq },
  { TASK_NORM_B, UEDP_TASK_PRI_LEVEL_6, UEDP_TASK_PRI_LEVEL_6, false, NULL, NULL, tnorm_b_nhler, {0}, tnorm_b_msgq },
  { TASK_NORM_C, UEDP_TASK_PRI_LEVEL_5, UEDP_TASK_PRI_LEVEL_5, false, NULL, NULL, tnorm_c_nhler, {0}, tnorm_c_msgq },
  { TASK_NORM_D, UEDP_TASK_PRI_LEVEL_4, UEDP_TASK_PRI_LEVEL_4, false, NULL, NULL, tnorm_d_nhler, {0}, tnorm_d_msgq },
  { TASK_NORM_E, UEDP_TASK_PRI_LEVEL_3, UEDP_TASK_PRI_LEVEL_3, false, NULL, NULL, tnorm_e_nhler, {0}, tnorm_e_msgq },
  { UEDP_TASK_NORM_EOT_ID, UEDP_TASK_PRI_LEVEL_0, UEDP_TASK_PRI_LEVEL_0, false, NULL, NULL, NULL, {0}, NULL }
};

//ANCHOR - Khai báo bảng task poll
task_poll_t app_poll_table[] = {
  { UEDP_TASK_POLL_EOT_ID, false, NULL }
};


void tnorm_usr_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_USR_START) {
    printf("[USR] RECV USR_START -> POST USR_START TO A\n");
    ui32 trace_marker = 0x01;
    uedp_ctrl_trace_custom(0x0101, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_A, SIG_USR_START, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_USR);
      uedp_msg_set_data_val(msg, 0x01, ui8);
      uedp_task_norm_post_msg(TASK_NORM_A, msg);
    }

  }
  if (msg->sig == SIG_USR_END) {
    printf("[USR] RECV USR_END\n");
    printf("[USR] END\n");

  }
  system_action_count++;
}

void tnorm_a_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_USR_START) {
    printf("[A] RECV USR_START -> POST 0x65 TO B\n");
    ui32 trace_marker = 0x02;
    uedp_ctrl_trace_custom(0x0102, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_B, SIG_0X65, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_A);
      uedp_msg_set_data_val(msg, 0x65, ui16);
      uedp_task_norm_post_msg(TASK_NORM_B, msg);
    }

  }
  if (msg->sig == SIG_0X49) {
    printf("[A] RECV 0x49 -> POST 0x65 TO C\n");
    ui32 trace_marker = 0x06;
    uedp_ctrl_trace_custom(0x0106, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg =
      uedp_msg_alloc(TASK_NORM_C, SIG_0X65, UEDP_MSG_TYPE_BLANK);
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_A);
      uedp_msg_set_data_val(msg, 0x65, ui16);
      uedp_task_norm_post_msg(TASK_NORM_C, msg);
    }

  }
  if (msg->sig == SIG_0XAA) {
    printf("[A] RECV 0xAA -> IGNORE\n");

  }
  system_action_count++;
}

void tnorm_b_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_0X65) {
    printf("[B] RECV 0x65 -> POST 0xB7 TO D\n");
    ui32 trace_marker = 0x03;
    uedp_ctrl_trace_custom(0x0103, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_D, SIG_0XB7, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_B);
      uedp_msg_set_data_val(msg, 0xB7, ui16);
      uedp_task_norm_post_msg(TASK_NORM_D, msg);
    }

  }
  if (msg->sig == SIG_0X9F) {
    printf("[B] RECV 0x9F -> POST SIG_USR_END TO USR\n");
    ui32 trace_marker = 0x09;
    uedp_ctrl_trace_custom(0x0109, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_USR, SIG_USR_END, UEDP_MSG_TYPE_BLANK
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_B);
      uedp_task_norm_post_msg(TASK_NORM_USR, msg);
    }

  }
  system_action_count++;
}

void tnorm_c_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_0X65) {
    printf("[C] RECV 0X65 -> POST 0x18 TO E\n");
    ui32 trace_marker = 0x05;
    uedp_ctrl_trace_custom(0x0105, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_E, SIG_0X18, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_C);
      uedp_msg_set_data_val(msg, 0x18, ui16);
      uedp_task_norm_post_msg(TASK_NORM_E, msg);
    }

  }
  if (msg->sig == SIG_0X03) {
    printf("[C] RECV 0x03 -> POST 0x9F TO B\n");
    ui32 trace_marker = 0x08;
    uedp_ctrl_trace_custom(0x0108, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_B, SIG_0X9F, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_C);
      uedp_msg_set_data_val(msg, 0x9F, ui16);
      uedp_task_norm_post_msg(TASK_NORM_B, msg);
    }

  }
  system_action_count++;
}

void tnorm_d_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_0XB7) {
    printf("[D] RECV 0xB7 -> PUBLISH 0x03 TO C, E\n");
    ui32 trace_marker = 0x04;
    uedp_ctrl_trace_custom(0x0104, &trace_marker, 0, &trace_marker);
    uedp_msg_publish(SIG_0X03, NULL, 0);

  }
  system_action_count++;
}

void tnorm_e_nhler(uedp_msg_t* msg) {
  if (msg->sig == SIG_0X03) {
    printf("[E] RECV 0x03 -> POST 0x49 TO A\n");
    ui32 trace_marker = 0x07;
    uedp_ctrl_trace_custom(0x0107, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_A, SIG_0X49, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_E);
      uedp_msg_set_data_val(msg, 0x49, ui16);
      uedp_task_norm_post_msg(TASK_NORM_A, msg);
    }

  }
  if (msg->sig == SIG_0X18) {
    printf("[E] RECV 0x18 -> POST 0xAA TO A\n");
    ui32 trace_marker = 0x0A;
    uedp_ctrl_trace_custom(0x010A, &trace_marker, 0, &trace_marker);

    uedp_msg_t* msg = uedp_msg_alloc(
      TASK_NORM_A, SIG_0XAA, UEDP_MSG_TYPE_ALLOC
    );
    if (msg != NULL) {
      uedp_msg_set_src_task_id(msg, TASK_NORM_E);
      uedp_msg_set_data_val(msg, 0xAA, ui16);
      uedp_task_norm_post_msg(TASK_NORM_A, msg);
    }
  }
  system_action_count++;
}

void logic_init(void) {
  uedp_task_norm_create(app_task_table);
  uedp_task_poll_create(app_poll_table);
  { task_norm_t task_list[] = { { TASK_NORM_C }, { TASK_NORM_E }, { UEDP_TASK_NORM_EOT_ID } }; uedp_msg_register_topic(SIG_0X03, task_list); }
  uedp_msg_t* start_msg = uedp_msg_alloc(TASK_NORM_USR, SIG_USR_START, 0u);
  if (start_msg) {
    uedp_task_norm_post_msg(TASK_NORM_USR, start_msg); 
  }
}

int app_main(void) {
  uedp_core_init();
  logic_init();
  while (1) {
    RETR_STAT retr =  uedp_task_scheduler();
    if (retr == STAT_NRDY) {
      break; 
    }
  }
  return system_action_count;
}
