/**
 * @file p_memrp.h
 * @author Shang Huang
 * @brief PAL Memory Reporter header file for UEDP project
 * @version 0.1
 * @date 2026-04-30
 * @copyright MIT License
 */
#ifndef __PAL_MEMRP_H__
  #define __PAL_MEMRP_H__

  /**
   * @brief Khai báo thư viện sử dụng
   */

  #include "uedp_core.h"
  #include "uedp_msg.h"
  #include "uedp_itnlog.h"

  /**
   * @brief Cấu trúc thông tin báo cáo bộ nhớ cho một target cụ thể
   * @attention `target` có thể là bất kỳ loại Pool nào (Blank, Alloc, Extal, Timer, ISR, Task Queue, v.v.),
   * @param target Con trỏ đến mảng chứa các elements như pool, task message queue, timer pool,
   *               sử dụng void* để có thể áp dụng cho bất kỳ loại Pool nào (Blank, Alloc, Extal, Timer, ISR, Task Queue, v.v.)
   * @param type Loại đối tượng bộ nhớ
   * @param used Số lượng elements đang được sử dụng trong Pool
   * @param max_used Số lượng elements tối đa đã từng được sử dụng trong Pool
   * @param total Tổng số elements có thể chứa trong Pool
   */
  typedef struct p_memrp_info_t {
    void* target;
    const char* name; // Tên của target để dễ dàng nhận biết trong báo cáo, có thể là "Blank Pool", "Alloc Pool", "Extal Pool", "Timer Pool", "ISR Queue", "Task A Queue", v.v.
    uedp_msg_type_t type;
    ui8 used;
    ui8 max_used;
    ui8 total;
  } p_memrp_info_t;

  /**
   * @brief Hàm báo cáo thông tin bộ nhớ của một target cụ thể qua internal logger (itnlog)
   * @param info Con trỏ đến cấu trúc chứa thông tin bộ nhớ cần báo cáo, bao gồm target, used, max_used và total
   * @attention Mỗi loại Pool có một buffer tĩnh riêng để giữ chuỗi báo cáo, vì itnlog chỉ lưu con trỏ đến chuỗi
   *            và chỉ format khi dump. Không gọi báo cáo lặp cùng một loại Pool trước khi dump,
   *            nếu không báo cáo trước sẽ bị ghi đè.
   */
  void p_memrp_report(p_memrp_info_t* info);

  /**
   * @brief Thiết lập hàm đầu ra cho itnlog, thông tin memrp chỉ đi qua itnlog và không có đường xuất riêng
   * @param output_fn Hàm đầu ra của itnlog, được gọi khi dump log
   * @note Đây là wrapper của uedp_itnlog_set_output(), do đó ảnh hưởng đến toàn bộ log của itnlog
   */
  void p_memrp_set_output(uedp_itnlog_output_func_t output_fn);

  /**
   * @brief Hàm này được định nghĩa là weak để cho phép người dùng tùy chỉnh cách lấy thông tin bộ nhớ phần cứng nếu cần thiết.
   */
	UEDP_ATTR_WEAK void p_memrp_get_sys_info(ui32 *rom_used, ui32 *ram_used, ui32 *stack_curr);

#endif
