# BÁO CÁO BÀI TẬP: TỐI ƯU HÓA THUẬT TOÁN

## I. Thông tin sinh viên và Học phần
* **Tên môn học:** Cấu trúc dữ liệu và giải thuật (25CTT6)
* **Thời gian học:** Học kỳ 2 - Năm học 2025-2026

### Danh sách thành viên
| STT | Họ và tên | Mã số sinh viên (MSSV) |
| :--- | :--- | :--- |
| 1 | Trịnh Nguyễn Minh Tài | 25120433 |
| 2 | Trần Minh Tường | 25120466 |

---

## II. Lần chạy thứ nhất: Thuật toán tốt nhất và Phương thức tối ưu

### Bài A: Integer Sort
* **Thuật toán:** Merge Sort dùng mảng tĩnh toàn cục.
* **Độ phức tạp:** Thời gian O(N log N), Không gian O(N).
* **Cải tiến & Tối ưu:**
  * **Mảng tĩnh toàn cục (`a` và `temp`):** Tránh tràn bộ nhớ Stack khi N = 10^5, tăng tốc độ truy cập vùng nhớ so với cấp phát động `new`.
  * **Fast I/O & Ký tự `'\n'`:** Tắt đồng bộ luồng bằng `ios::sync_with_stdio(false); cin.tie(nullptr);` và bỏ `endl` để tăng tốc đọc ghi dữ liệu lớn.
* **Lý do chọn:** Tốc độ luôn ổn định ở mức O(N log N), không bị sụp đổ về O(N^2) khi gặp bẫy dãy số đã tăng/giảm dần như QuickSort thông thường.

### Bài B: Lexicographic Sort
* **Thuật toán:** Merge Sort mảng tĩnh toàn cục chứa `std::string`.
* **Độ phức tạp:** Thời gian trung bình O(N log N), tệ nhất O(L * N log N) (L là độ dài chuỗi). Không gian O(N * L).
* **Cải tiến & Tối ưu:** Duy trì mảng toàn cục và cơ chế Fast I/O để hệ thống quản lý bộ nhớ chuỗi ổn định, giảm thiểu phân mảnh dữ liệu.
* **Lý do chọn:** Giữ vững hiệu năng ổn định bất kể giá trị đầu vào, loại bỏ hoàn toàn rủi ro bị mất cân bằng phân hoạch khi gặp test case chứa hàng ngàn chuỗi trùng lặp.

### Bài C: Length-aware Lexicographic String Sort
* **Thuật toán:** Merge Sort mảng tĩnh kết hợp hàm so sánh tự định nghĩa (Custom Comparator).
* **Độ phức tạp:** Thời gian tốt nhất O(N log N), tệ nhất O(L * N log N). Không gian O(N * L).
* **Cải tiến & Tối ưu:**
  * **Đánh giá ngắn mạch (Short-circuit):** Kiểm tra `a[i].length() < a[j].length()` trước. Do hàm `.length()` tốn O(1) nên nếu chuỗi lệch độ dài sẽ bỏ qua luôn phép so sánh nội dung O(L) ở vế sau.
* **Lý do chọn:** Merge Sort bản chất là thuật toán sắp xếp ổn định (Stable Sort), tự động bảo toàn đúng thứ tự gốc của các chuỗi hoàn toàn giống nhau theo yêu cầu đề bài.

## III. Chiến lược sinh dữ liệu thử nghiệm (`test_gen.cpp`)

### 1. Cách thức sinh test case trong `test_gen.cpp`
File `test_gen.cpp` được cài đặt dưới dạng một công cụ dòng lệnh nhận tham số bài toán (`int`, `strlexi`, `strlenlexi`) và mã số bộ test (`1` đến `5`). Quy trình sinh dữ liệu tuân thủ các quy tắc sau:
* **Sinh kích thước tối đa (Max Scale):** Đẩy số lượng phần tử lên mức tối đa theo giới hạn đề bài để kiểm tra sức chịu tải của thuật toán ($N = 100.000$ cho bài A, B và $N = 10.000$ cho bài C).
* **Cố định Seed ngẫu nhiên (Fixed Seeding):** Nhóm đã thay thế cơ chế sinh ngẫu nhiên theo thời gian thực bằng thuật toán `std::mt19937` với các số seed cố định (`25120433` và `42`). Điều này đảm bảo dữ liệu sinh ra ở các lần chạy hoàn toàn trùng khớp nhau, phục vụ việc đo đạc thời gian chính xác.

---

### 2. Thuật toán mục tiêu và Cơ chế bẫy tăng thời gian chạy (Anti-testcases)

Dữ liệu được thiết kế có chủ đích nhằm vào các điểm yếu khi rẽ nhánh của CPU, ép các phép so sánh chuỗi phải quét kịch trần độ dài, hoặc phá vỡ tính cân bằng của các thuật toán phân hoạch dựa trên Pivot (như QuickSort).

#### A. Đối với Bài A (Integer Sort)
* **Thuật toán nhắm tới:** QuickSort chọn pivot cố định (đầu/cuối mảng) và các hàm đệ quy sâu không khử.
* **Chi tiết bẫy qua 5 test case:**
    * **Test 1 (`genA_1` - Dãy tăng dần liên tục):** Ép QuickSort chọn phần tử đầu làm pivot rơi vào trạng thái phân hoạch tệ nhất, đẩy độ phức tạp từ O(N log N) thành O(N^2) và dễ gây lỗi tràn bộ nhớ Stack.
    * **Test 2 (`genA_2` - Dãy đồng nhất):** Sinh ra mảng gồm 100.000 phần tử đều có giá trị bằng `INT_MAX`. Test này bẫy các hàm phân hoạch không chia đều các phần tử bằng nhau về hai phía, khiến mảng bị lệch hoàn toàn về một bên.
    * **Test 3 (`genA_3` - Dãy tăng dần có biến động biên):** Dãy số tăng dần từ 1 đến N-1 và phần tử cuối cùng là `INT_MAX`. Kiểm tra khả năng xử lý của thuật toán khi gặp dữ liệu gần như đã sắp xếp hoàn chỉnh nhưng có phần tử biên ở cuối.
    * **Test 4 (`genA_4` - Dãy chứa số lượng lớn giá trị biên âm):** Sinh ra N-1 phần tử `INT_MIN` và phần tử cuối là `INT_MAX`. Test này bẫy các thuật toán so sánh dấu hoặc phân hoạch dựa trên phần tử cuối mảng.
    * **Test 5 (`genA_5` - Tráo đổi ngẫu nhiên giá trị đối cực):** Đưa vào mảng 60.000 số biên độ lớn (`INT_MIN + i` và `INT_MAX - i`), 30.000 số 0 và 10.000 số ngẫu nhiên đan dấu, sau đó dùng `std::shuffle` với seed `25120433`. Sự hỗn loạn này làm tê liệt bộ dự đoán rẽ nhánh của CPU, ép CPU phải xóa và nạp lại đường ống lệnh liên tục.

#### B. Đối với Bài B (Lexicographic Sort)
* **Thuật toán nhắm tới:** Các hàm so sánh chuỗi tuần tự thông thường và thao tác gán sao chép chuỗi liên tục tốn chi phí deep copy.
* **Chi tiết bẫy qua 5 test case:**
    * **Test 1 (`genB_1` - Chuỗi ngắn lặp lại cấu trúc):** Nhân bản liên tục chuỗi ký tự giới hạn (`charset = "fF"`) thành các chuỗi có độ dài cố định là 50 ký tự. Sự tương đồng cao ép các thuật toán phải so sánh sâu vào trong chuỗi.
    * **Test 2 (`genB_2` - Tiền tố lặp dài 3 ký tự biến đổi):** Sinh các chuỗi có 96 ký tự đầu hoàn toàn là `'a'`, chỉ có 3 ký tự cuối thay đổi tăng dần từ từ theo hệ cơ số 26. Toán tử so sánh bắt buộc phải quét qua 96 ký tự trùng nhau mới đưa ra được kết quả, kéo chi phí so sánh lên kịch trần O(L).
    * **Test 3 (`genB_3` - Phân mảnh dữ liệu lệch):** Sinh ra 95.000 chuỗi toàn ký tự `'a'` (dài 100 ký tự) và 5.000 chuỗi còn lại dài 100 ký tự nhưng có ký tự cuối biến đổi từ `'b'` đến `'z'`. Sự lệch pha số lượng này gây mất cân bằng nghiêm trọng cho các thuật toán chọn pivot ngẫu nhiên.
    * **Test 4 (`genB_4` - Tiền tố lặp dài 1 ký tự biến đổi):** Sinh các chuỗi có 99 ký tự đầu hoàn toàn giống nhau (`'a'`), chỉ khác biệt đúng ký tự thứ 100. Ép thuật toán phải duyệt qua toàn bộ chiều dài chuỗi mới phân biệt được thứ tự từ điển.
    * **Test 5 (`genB_5` - Bẫy hỗn hợp cực hạn):** Gom 30.000 chuỗi tăng dần ở đuôi, 30.000 chuỗi giảm dần ở đuôi, 30.000 chuỗi toàn ký tự `'a'` và 10.000 chuỗi ngẫu nhiên ký tự đuôi, sau đó tiến hành trộn bằng `std::shuffle` với seed `42`. Bộ test này làm giảm hiệu quả của bộ đệm Cache do dữ liệu bị xáo trộn liên tục.

#### C. Đối với Bài C (Length-aware Lexicographic String Sort)
* **Thuật toán nhắm tới:** Thuật toán sử dụng hàm so sánh đa tiêu chí lồng nhau không tối ưu và các cấu trúc dữ liệu cấp phát động liên tục.
* **Chi tiết bẫy qua 5 test case:**
    * **Test 1 (`genC_1` - Biến thiên độ dài tăng dần theo chu kỳ):** Sinh chuỗi có độ dài tuần hoàn tăng dần từ 10 đến 100 ký tự (`10 + i % 91`). Độ dài phần tử kề nhau thay đổi liên tục ép CPU dễ đoán sai nhánh khi đánh giá điều kiện so sánh độ dài.
    * **Test 2 (`genC_2` - Trùng độ dài tối đa và lặp tiền tố):** Sinh các chuỗi có cùng độ dài 100 ký tự, trong đó 99 ký tự đầu là `'a'` và ký tự cuối biến đổi. Thuật toán buộc phải vượt qua lớp kiểm tra độ dài (bằng nhau) để tiến sâu vào lớp quét ký tự từ điển $O(L)$.
    * **Test 3 (`genC_3` - Biến thiên độ dài giảm dần theo chu kỳ):** Sinh chuỗi có độ dài giảm dần theo chu kỳ từ 91 xuống 10 ở đoạn đầu, và từ 100 xuống 10 ở đoạn sau. Đảo ngược cơ chế bẫy rẽ nhánh độ dài so với Test 1.
    * **Test 4 (`genC_4` - Độ dài cố định kết hợp tiền tố trùng):** Sinh ra 8.000 chuỗi toàn ký tự `'a'` dài 50 ký tự (`maxLen / 2`) và 2.000 chuỗi dài 50 ký tự có ký tự cuối biến đổi từ `'a'` đến `'z'`. Ép hệ thống kiểm tra đa khóa trên một phân khúc độ dài ngắn hơn nhưng có mật độ trùng lặp cao.
    * **Test 5 (`genC_5` - Bẫy đa tiêu chí lồng nhau trộn lẫn):** Trộn lẫn 3.000 chuỗi biến thiên độ dài, 3.000 chuỗi trùng 99 ký tự tiền tố, 3.000 chuỗi cố định độ dài 60 ký tự và 1000 chuỗi ngẫu nhiên ký tự đuôi, sau đó trộn bằng `std::shuffle`. Sự đan xen này kiểm tra khả năng xử lý của hàm so sánh khi điều kiện độ dài và từ điển thay đổi liên tục.

## IV. Lần chạy thứ hai: Thuật toán tốt nhất và Phương thức tối ưu hóa nâng cao

### Bài A: Integer Sort (Lần 2)
* **Thuật toán:** Merge Sort truyền tham chiếu kết hợp `std::vector`.
* **Độ phức tạp:** Thời gian $O(N \log N)$, Không gian $O(N)$.
* **Cải tiến & Tối ưu:** * Truyền vector dưới dạng tham chiếu `vector<int>&` trong hàm `mergesort` và `merge` để tránh sao chép mảng khi gọi hàm.
  * Khởi tạo kích thước vector `a(n)` và `temp(n)` một lần duy nhất trong hàm `main` giúp co giãn bộ nhớ chuẩn theo biến `n`, tránh lãng phí RAM so với mảng tĩnh cố định ở lần 1.

### Bài B: Lexicographic Sort (Lần 2)
* **Thuật toán:** Sắp xếp nhanh Cơ số 3 nhánh (**3-Way Radix Quicksort**) kết hợp **Sắp xếp gián tiếp**.
* **Độ phức tạp:** Thời gian trung bình $O(N \log N)$, tiệm cận tuyến tính $O(D * N)$ khi trùng tiền tố. Không gian $O(\log N)$.
* **Cải tiến & Tối ưu:**
  * **Sắp xếp gián tiếp:** Chỉ chuyển đổi chuỗi sang con trỏ thô `const char*` qua hàm `.c_str()`. Khi `swap`, chương trình chỉ hoán vị các con trỏ 8-byte chứ không sao chép sâu (deep copy) chuỗi ký tự, tiết kiệm băng thông bộ nhớ.
  * **Phá bẫy tiền tố dài:** Thuật toán chia mảng thành 3 nhánh (nhỏ hơn, bằng, lớn hơn) dựa vào ký tự tại vị trí `x`. Ở tầng đệ quy sau của nhánh "bằng", chỉ số được tăng lên `x + 1`, nghĩa là các ký tự trùng nhau đã xét sẽ **không bao giờ bị duyệt lại**.
  * Ép kiểu `(unsigned char)` để xử lý an toàn dải ký tự từ 0 đến 255 và quy ước ký tự kết thúc `\0` có giá trị `-1` để ngắt đệ quy chính xác.
### Bài C: Length-aware Lexicographic String Sort (Lần 2)
* **Thuật toán:** Merge Sort mảng tĩnh kết hợp **Sắp xếp gián tiếp** và **Mảng char kiểu C**.
* **Độ phức tạp:** Thời gian $O(N \log N)$, Không gian cố định $O(N \cdot L)$ do cấp phát tĩnh toàn cục.
* **Cải tiến & Tối ưu:**
  * **Dùng mảng char hai chiều (`pool[MAX][MAXLEN]`):** Thay thế `std::string` để triệt tiêu chi phí cấp phát và giải phóng bộ nhớ động tại runtime.
  * **Sắp xếp gián tiếp qua mảng `arr`:** Hàm `merge` chỉ hoán vị các chỉ số nguyên (4-byte) trong mảng `arr` thay vì dịch chuyển chuỗi ký tự thô, đưa chi phí gán từ $O(L)$ về $O(1)$.
  * **Lưu trước độ dài (`lens[i]`):** Tính sẵn độ dài bằng `strlen` ngay khi nhập. Khi so sánh chỉ cần gọi mảng mất $O(1)$, không phải tính lại qua mỗi tầng đệ quy.
  * **Tận dụng `strcmp`:** Khi chuỗi bằng độ dài, gọi hàm hệ thống `strcmp` để so sánh ký tự ở tốc độ tối đa, giúp mảng chạy mượt mà dưới 1.0 giây.
