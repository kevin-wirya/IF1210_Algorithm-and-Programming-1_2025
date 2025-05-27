#include "common.h"

static int extractNumbersFromString(char* line, int* outputArray, int maxOutput) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < maxOutput) {
        // Skip leading spaces
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        // If end of line, break
        if (line[i] == '\0') {
            break;
        }

        // Find the end of the current number
        int start_num = i;
        while (line[i] != ' ' && line[i] != '\t' && line[i] != '\0') {
            i++;
        }
        // Null-terminate the number string for atoi
        char temp_char = line[i]; // Save character at current position
        line[i] = '\0'; // Temporarily null-terminate

        outputArray[count] = atoi(&line[start_num]);
        count++;

        line[i] = temp_char; // Restore the character
    }
    return count;
}

User *findUserById(ListDin* users, int id) {
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].id == id) {
            return &users->buffer[i]; // Mengembalikan pointer ke User jika ditemukan
        }
    }
    return NULL; // Mengembalikan NULL jika user tidak ditemukan
}

// void loadConfig(const char* filename, Denah* denah_rumah_sakit, ListDin* users) {
//     FILE* file = fopen(filename, "r");

//     char line[MAX_LINE_LENGTH];
//     int lineNum = 0;
//     int extracted_numbers[50]; // Array untuk menyimpan angka yang diekstrak dari baris
//     int num_extracted_numbers;

//     while (fgets(line, sizeof(line), file) != NULL) {
//         lineNum++;
//         line[strcspn(line, "\n")] = '\0';
//         if (strlen(line) == 0) { 
//             continue;
//         }

//         num_extracted_numbers = extractNumbersFromString(line, extracted_numbers, MAX_FIELDS_PER_LINE);

//         if (lineNum == 1) { // Baris pertama: ukuran denah (rows cols) [cite: 352]
//             if (num_extracted_numbers >= 2) {
//                 denah_rumah_sakit->rows = extracted_numbers[0]; // Rows [cite: 352]
//                 denah_rumah_sakit->cols = extracted_numbers[1]; // Cols [cite: 352]
//             }
//         } else if (lineNum == 2){
//              if (num_extracted_numbers >= 2) {
//                 denah_rumah_sakit->kapasitas_ruangan = extracted_numbers[0]; 
//                 denah_rumah_sakit->kapasitas_antrian = extracted_numbers[1]; 
//             }
          // else if (lineNum >= 3 && lineNum <= denah_rumah_sakit->rows * denah_rumah_sakit->cols + 2) { // Baris ketiga hingga kedelapan: state antrian ruangan [cite: 354]
        //     int ruangan_idx = lineNum - 3;

        //     if (ruangan_idx < denah_rumah_sakit->rows * denah_rumah_sakit->cols) { // Pastikan indeks valid
        //         int id_dokter = extracted_numbers[0]; // ID Dokter [cite: 355]
        //         denah_rumah_sakit->status_ruangan[ruangan_idx / denah_rumah_sakit->cols][ruangan_idx % denah_rumah_sakit->cols - 1] = id_dokter; // Perbaikan: Gunakan 'denah_rumah_sakit'

        //         int current_num_idx = 1; // Indeks untuk angka yang sudah diekstrak

                // Pasien di dalam ruangan [cite: 355]
                // if (num_extracted_numbers > current_num_idx) {
                //     int num_pasien_in_room = extracted_numbers[current_num_idx];
                //     current_num_idx++;

                //     for (int i = 0; i < num_pasien_in_room; i++) {
                //         if (num_extracted_numbers > current_num_idx) {
                //             // PERBAIKAN: Enqueue ke 'dalam_ruangan'
                //             enqueue(&denah_rumah_sakit->dalam_ruangan[ruangan_idx / denah_rumah_sakit->cols][ruangan_idx % denah_rumah_sakit->cols], extracted_numbers[current_num_idx]); // ID pasien di dalam ruangan [cite: 355]
                //             current_num_idx++;
                //         }
                //     }
                // }

                // Pasien di antrian luar ruangan [cite: 356]
            //     if (num_extracted_numbers > current_num_idx) {
            //         int num_pasien_antrian_luar = extracted_numbers[current_num_idx]; // Jumlah pasien antrian luar
            //         current_num_idx++;

            //         for (int i = 0; i < num_pasien_antrian_luar; i++) {
            //             if (num_extracted_numbers > current_num_idx) {
            //                 // PERBAIKAN: Tetap enqueue ke 'antrian_ruangan' (ini sudah benar untuk antrian luar)
            //                 enqueue(&denah_rumah_sakit->antrian_ruangan[ruangan_idx / denah_rumah_sakit->cols][ruangan_idx % denah_rumah_sakit->cols], extracted_numbers[current_num_idx]); // ID pasien antrian luar [cite: 356]
            //                 current_num_idx++;
            //             }
            //         }
            //     }
            // } 
             
//         }
//     fclose(file);
// }
