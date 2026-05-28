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

### Bài A: Integer Sort (Sắp xếp dãy số nguyên)

#### 1. Thuật toán cài đặt tốt nhất ở lần 1
* **Thuật toán sử dụng:** Sắp xếp trộn (Merge Sort) cài đặt bằng mảng tĩnh toàn cục.
* **Độ phức tạp thời gian:** O(N log N) cho mọi trường hợp.
* **Độ phức tạp không gian:** O(N) do cần mảng phụ temp để trộn dữ liệu.

#### 2. Các phương thức tối ưu hóa trong mã nguồn
* **Dùng mảng tĩnh toàn cục:** Thay vì khai báo `int a[MAX]` trong hàm `main` (dễ bị tràn bộ nhớ Stack khi N = 10^5) hoặc cấp phát động `new` (tốn thời gian quản lý bộ nhớ Heap), nhóm đưa hai mảng `a` và `temp` ra ngoài phạm vi toàn cục. Mảng được cấp phát sẵn khi chương trình khởi động nên truy cập nhanh hơn.
* **Tối ưu nhập xuất (Fast I/O):** Đặt `ios::sync_with_stdio(false); cin.tie(nullptr);` ở đầu hàm `main` để ngắt đồng bộ giữa luồng C++ và C, giúp tốc độ đọc dữ liệu bằng `cin` nhanh tương đương `scanf`.
* **Hạn chế dùng std::endl:** Dùng ký tự `'\n'` để xuống dòng nhằm tránh việc hệ thống phải liên tục xóa bộ đệm (flush), tiết kiệm thời gian khi xuất 10^5 dòng.

#### 3. Lý giải lựa chọn cài đặt ở lần 1
* **Tránh bẫy dữ liệu suy biến:** Khuyết điểm lớn nhất của QuickSort thông thường là nếu chọn Pivot không tốt gặp phải dãy đã sắp xếp sẵn hoặc dãy đảo ngược, độ phức tạp sẽ bị đẩy lên O(N^2) gây quá thời gian (TLE). Merge Sort chia đôi mảng một cách cố định nên thời gian chạy luôn ổn định ở mức O(N log N) với mọi cấu trúc dữ liệu đầu vào.
* **Tận dụng bộ nhớ đệm (Cache Locality):** Việc duyệt mảng tĩnh liên tục giúp CPU nạp dữ liệu vào Cache hiệu quả hơn so với các cấu trúc dữ liệu dùng con trỏ phân tán (như danh sách liên kết).
* **Tránh tràn số khi tính điểm giữa:** Dùng công thức `int mid = left + (right - left) / 2;` thay vì `(left + right) / 2` để đảm bảo an toàn khi chỉ số mảng lớn.

---

### Bài B: Lexicographic Sort (Sắp xếp chuỗi theo thứ tự từ điển)

#### 1. Thuật toán cài đặt tốt nhất ở lần 1
* **Thuật toán sử dụng:** Sắp xếp trộn (Merge Sort) kết hợp hệ thống mảng tĩnh toàn cục chứa các đối tượng chuỗi (`std::string`).
* **Độ phức tạp thời gian:** Trung bình là O(N log N). Trường hợp tệ nhất là O(L * N log N) với L là độ dài chuỗi (từ 10 đến 100 ký tự) do tốn thêm chi phí so sánh ký tự.
* **Độ phức tạp không gian:** O(N * L) để lưu các chuỗi trong mảng phụ `temp`.

#### 2. Các phương thức tối ưu hóa trong mã nguồn
* **Mảng chuỗi tĩnh toàn cục:** Khai báo `string a[MAX], temp[MAX]` toàn cục để cố định vùng nhớ, giảm thiểu việc hệ điều hành phải liên tục cấp phát và giải phóng vùng nhớ động cho các đối tượng chuỗi.
* **Bật Fast I/O và dùng '\n':** Do số lượng chuỗi đầu vào lên tới 10^5, việc áp dụng Fast I/O giúp giảm đáng kể thời gian đọc ghi chuỗi văn bản.

#### 3. Lý giải lựa chọn cài đặt ở lần 1
* **Xử lý chuỗi trùng lặp an toàn:** Khi bộ test có nhiều chuỗi giống hệt nhau, QuickSort thông thường dễ bị phân hoạch lệch và mất thời gian. Merge Sort không bị ảnh hưởng bởi giá trị phần tử nên giữ được tốc độ ổn định.
* **Kiểm soát số lần sao chép chuỗi:** Bản chất phép gán chuỗi `std::string` sẽ tốn chi phí sao chép dữ liệu (deep copy). Quy trình trộn của Merge Sort có số lần gán cố định và tuần tự, giúp kiểm soát được chi phí này không bị bùng nổ.

---

### Bài C: Length-aware Lexicographic String Sort (Sắp xếp chuỗi theo độ dài và từ điển)

#### 1. Thuật toán cài đặt tốt nhất ở lần 1
* **Thuật toán sử dụng:** Sắp xếp trộn (Merge Sort) mảng tĩnh, cài đặt hàm so sánh tự định nghĩa (Custom Comparator) để xử lý hai điều kiện.
* **Độ phức tạp thời gian:** 
    * Tốt nhất: O(N log N) khi các chuỗi có độ dài khác nhau hoàn toàn.
    * Tệ nhất: O(L * N log N) khi tất cả các chuỗi có cùng độ dài L.
* **Độ phức tạp không gian:** O(N * L), nằm trong giới hạn 256 MB nhờ khống chế kích thước mảng tĩnh vừa đủ.

#### 2. Các phương thức tối ưu hóa trong mã nguồn
* **Đánh giá ngắn mạch (Short-circuit Evaluation):** Điều kiện so sánh được viết là:
  `if(a[i].length() < a[j].length() || (a[i].length() == a[j].length() && a[i] < a[j]))`
  Nếu chuỗi `a[i]` có độ dài nhỏ hơn `a[j]`, chương trình sẽ lấy luôn kết quả mà không cần chạy vế sau. Hàm `.length()` của C++ chạy mất O(1) nên cách này giảm được rất nhiều phép so sánh ký tự O(L) không cần thiết.
* **Đảm bảo Fast I/O:** Giữ nguyên cơ chế đọc ghi nhanh để tránh bị quá giới hạn 1.0 giây của đề bài.

#### 3. Lý giải lựa chọn cài đặt ở lần 1
* **Bảo toàn thứ tự gốc (Stable Sort):** Đề bài yêu cầu giữ nguyên thứ tự của các chuỗi hoàn toàn giống nhau. Merge Sort bản chất là thuật toán sắp xếp ổn định, nên khi hai chuỗi bằng nhau cả về độ dài lẫn nội dung, phần tử ở mảng bên trái luôn được xếp trước mà không cần tốn thêm biến để lưu chỉ số ban đầu.

---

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

### Bài A: Integer Sort (Sắp xếp dãy số nguyên - Lần 2)

#### 1. Thuật toán cài đặt tốt nhất ở lần 2
* **Thuật toán sử dụng:** Sắp xếp cơ số theo Byte (**Radix Sort - Cơ số 256 / 8 lượt quét**), đây là thuật toán phân phối không dựa trên so sánh giá trị.
* **Độ phức tạp thời gian:** Tuyến tính O(K * N) với K = 8 (số byte của kiểu dữ liệu số nguyên 64-bit).
* **Độ phức tạp không gian:** O(N) do cần mảng đệm đầu ra `output` và mảng đếm tần suất `count[8][256]`.

#### 2. Các phương thức tối ưu hóa nâng cao
* **Xử lý số âm bằng toán tử XOR bit dấu:** Radix Sort thông thường chỉ chạy đúng với số không dấu. Nhóm dùng phép toán bit `a[i] ^= 0x8000000000000000LL;` để đảo bit dấu, dịch chuyển dải số nguyên về dạng không dấu để sắp xếp chính xác số âm mà không cần chia điều kiện `if-else`. Sau khi xếp xong thì XOR lại để trả về giá trị cũ.
* **Duyệt con trỏ thô (Raw Pointers):** Lấy trực tiếp địa chỉ vùng nhớ liên tục bằng `.data()`: `long long* src = a.data();`. Thao tác trực tiếp trên con trỏ giúp bỏ qua các bước kiểm tra biên mảng của thư viện, tăng tốc độ vòng lặp.
* **Đếm tần suất song song (Parallel Counting):** Khai báo mảng `count[8][256]` và đếm tần suất của cả 8 byte ngay trong **1 vòng lặp duy nhất** duyệt qua mảng `src`. Cách này giúp tiết kiệm số lần phải đọc lại mảng dữ liệu chính.
* **Bỏ qua lượt quét thừa (Skip Pass):** Kiểm tra nếu một byte có tần suất bằng đúng N (tất cả phần tử đều chung giá trị ở byte đó), chương trình sẽ `continue` bỏ qua lượt quét này. Tối ưu này cực kỳ hiệu quả với các test chứa nhiều giá trị biên trùng nhau như `genA_2` và `genA_4`.

#### 3. Cải tiến so với lần 1
* **Vượt qua giới hạn so sánh:** Merge Sort ở lần 1 bị giới hạn bởi độ phức tạp O(N log N). Khi N = 10^5, Radix Sort ở lần 2 đưa về độ phức tạp tuyến tính và hoàn toàn không dùng phép so sánh toán tử `<`, `>` nào, loại bỏ hoàn toàn rủi ro bị chậm do dữ liệu suy biến từ file sinh test.
* **Không bị lỗi rẽ nhánh:** Radix Sort tính vị trí trực tiếp bằng mảng cộng dồn tần suất `dst[c[dig]++] = src[i];`. Code sinh ra là các lệnh gán tuần tự, giúp CPU thực thi liên tục không bị nghẽn đường ống lệnh.

---

### Bài B: Lexicographic Sort (Sắp xếp chuỗi theo thứ tự từ điển - Lần 2)

#### 1. Thuật toán cài đặt tốt nhất ở lần 2
* **Thuật toán sử dụng:** Sắp xếp nhanh Cơ số 3 nhánh (**3-Way Radix Quicksort**) kết hợp lai với **Sắp xếp chèn (Insertion Sort)** cho các mảng con kích thước nhỏ.
* **Độ phức tạp thời gian:** Trung bình là O(N log N). Đối với dữ liệu trùng tiền tố dài, thuật toán tiếp cận mức tuyến tính O(D * N) với D là số ký tự phân biệt.
* **Độ phức tạp không gian:** O(log N) nhờ cơ chế đệ quy hoán vị tại chỗ, tiết kiệm bộ nhớ hơn lần 1.

#### 2. Các phương thức tối ưu hóa nâng cao
* **Chuyển vùng nhớ bằng `std::move`:** Trong hàm `insertionSort`, thay vì gán chuỗi thông thường (tốn chi phí deep copy ký tự), nhóm dùng `std::move(arr[j-1])` để chuyển quyền sở hữu vùng nhớ của chuỗi, giúp việc hoán vị chuỗi diễn ra nhanh hơn.
* **So sánh từ vị trí ký tự chỉ định:** Khi chạy sắp xếp chèn trên mảng con, hàm dùng `string::compare` truyền vào vị trí `d` để bỏ qua những ký tự đầu giống nhau đã được xác định ở các tầng đệ quy trước, chỉ so sánh phần đuôi còn lại.

#### 3. Cải tiến so với lần 1
* **Xử lý triệt để bẫy Tiền tố chung dài:** Ở lần 1, Merge Sort phải quét đi quét lại các ký tự giống nhau ở đầu chuỗi. Ở lần 2, 3-Way Radix Quicksort chia mảng thành 3 nhánh dựa trên ký tự tại vị trí thứ `x`. Nhánh "bằng pivot" ở tầng đệ quy sau sẽ tăng `x` lên 1, tức là các ký tự đã giống nhau sẽ **không bao giờ bị duyệt lại**.
* **Thuật toán lai cắt giảm chi phí đệ quy:** Khi mảng con còn dưới 16 phần tử, chương trình ngắt đệ quy và chuyển sang `insertionSort`. Sắp xếp chèn chạy trên mảng ngắn rất nhanh và tận dụng tốt bộ nhớ đệm Cache.
* **Sắp xếp tại chỗ (In-place):** Không cần dùng mảng phụ `temp[MAX]` như Merge Sort ở lần 1, giải thuật thực hiện hoán vị trực tiếp trên mảng gốc, tiết kiệm băng thông bộ nhớ RAM.

---

### Bài C: Length-aware Lexicographic String Sort (Sắp xếp chuỗi theo độ dài và từ điển - Lần 2)

#### 1. Thuật toán cài đặt tốt nhất ở lần 2
* **Thuật toán sử dụng:** Vẫn giữ khung giải thuật **Merge Sort** để đảm bảo tính ổn định, nhưng thay đổi cấu trúc lưu trữ: **Sắp xếp gián tiếp qua mảng chỉ số kết hợp Bộ đệm chuỗi thô kiểu C (Raw C-Strings Memory Pool)**.
* **Độ phức tạp thời gian:** Trung bình và tệ nhất là từ O(N log N) đến O(L * N log N).
* **Độ phức tạp không gian:** Cố định ở mức O(N * L) nhờ cơ chế cấp phát tĩnh mảng hai chiều ngay từ đầu.

#### 2. Các phương thức tối ưu hóa nâng cao
* **Dùng mảng `char` hai chiều kiểu C (`char pool[MAX][MAXLEN]`):** Loại bỏ hoàn toàn lớp bọc `std::string` của C++ (vốn có nhiều chi phí ẩn về quản lý bộ nhớ động tại runtime). Vùng nhớ được cấp phát tĩnh liên tục ngay khi mở chương trình.
* **Sắp xếp gián tiếp qua mảng chỉ số nguyên (`arr[MAX]`):** Chương trình không dịch chuyển hay hoán vị các chuỗi ký tự thô trên bộ nhớ. Mảng `arr[i]` chỉ lưu chỉ số (vị trí) của chuỗi. Khi trộn dữ liệu, hệ thống chỉ hoán vị các số nguyên 4-byte trong mảng chỉ số. Điều này đưa chi phí dịch chuyển dữ liệu từ O(L) về O(1).
* **Tính toán và lưu trước độ dài chuỗi:** Độ dài chuỗi được tính một lần duy nhất bằng `strlen` lúc nhập dữ liệu và lưu vào mảng `lens[i]`. Khi so sánh, lệnh `if(lens[i] != lens[j])` lấy giá trị ra mất O(1), không phải gọi lại hàm tính độ dài nhiều lần.
* **Sử dụng hàm hệ thống `strcmp`:** Khi hai chuỗi có độ dài bằng nhau, nhóm gọi hàm `strcmp` của thư viện `<cstring>` được tối ưu tốt ở tầng trình biên dịch để so sánh chuỗi nhanh hơn vòng lặp tự viết.

#### 3. Cải tiến so với lần 1
* **Bỏ hoàn toàn Overhead của `std::string`:** Việc chuyển sang mảng `char` thô loại bỏ các cơ chế tự động kiểm tra an toàn bộ nhớ của C++, giúp code chạy nhẹ hơn.
* **Giảm chi phí di chuyển dữ liệu trong hàm `merge`:** Lần 1, câu lệnh `temp[k++] = a[i++]` phải sao chép toàn bộ nội dung chuỗi. Lần 2, nhờ sắp xếp gián tiếp, câu lệnh `tmp[k++] = arr[i++]` chỉ di chuyển các biến số nguyên, CPU xử lý nhẹ nhàng hơn rất nhiều trên các test bẫy có chuỗi dài của bài C.
* **Tối ưu Cache tối đa:** Do mảng `char` hai chiều tĩnh cố định các chuỗi nằm kề nhau trên bộ nhớ vật lý, kết hợp với mảng chỉ số nguyên liên tục, dữ liệu nạp vào Cache đạt tỷ lệ chính xác cao, giúp chương trình chạy mượt mà dưới giới hạn 1.0 giây.