package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"strings"
)

func roomWidth(lines []string) (int, error) {
	if len(lines) == 0 {
		return 0, errors.New("Комната пуста") //empty room error recording
	}
	width := len(lines[0])
	for i, line := range lines {
		if len(line) != width { //invalid string check
			return 0, fmt.Errorf("строка %d: ожидалась ширина %d, получена %d", i+1, width, len(line))

		}
	}
	return width, nil
}

type Room struct { //ctruct for next convertation
	Type string   `json:"type"`
	Grid []string `json:"grid"`
}

func main() {
	if len(os.Args) != 2 { //run .go file check
		fmt.Println("Чтобы программа работала корректно : go run <file_name>")
		os.Exit(1)
	}
	file := os.Args[1]
	if !strings.HasSuffix(file, "txt") { //file format check
		fmt.Println("Неправильный формат файла, нужен .txt")
		return
	}
	namedata := strings.TrimSuffix(file, ".txt")
	output := namedata + ".json"
	data, err := os.ReadFile(file)
	if err != nil { //read file check
		fmt.Println(err, "Ошибка чтения комнаты")
		os.Exit(1)
	}

	text := string(data)
	text = strings.ReplaceAll(text, "\r\n", "\n")
	text = strings.TrimSuffix(text, "\n")
	if text == "" { //empty room check
		fmt.Println("Комната пуста")
		os.Exit(1)
	}
	lines := (strings.Split(text, "\n"))
	roomType, ok := strings.CutPrefix(lines[0], "type=")
	if ok == false { //ivalid room note check
		fmt.Println(err, "Первая строка должна начинаться с =type")
		os.Exit(1)
	}
	switch roomType { //approved room types
	case "normal", "treasure", "shop", "boss":

	default: //room type check
		fmt.Println("Неизвестный тип комнаты:", roomType)
		os.Exit(1)
	}
	grid := lines[1:]
	width, err := roomWidth(grid)
	if err != nil { //invalid room check
		fmt.Println(err, "Ошибка валидации комнаты")
		os.Exit(1)
	}
	if width != 14 || len(grid) != 7 { //room size check
		err := fmt.Errorf("ожидалась сетка 14х7, получена %dx%d", width, len(grid))
		fmt.Println(err)
		os.Exit(1)
	}
	for i, str := range grid { //symbols check
		for j, symbols := range str {
			if symbols != 'R' && symbols != 'B' && symbols != '.' {
				err := fmt.Errorf("ожидались символы 'R', 'B', '.', получены в ряду %d колонке %d недопустимые символы %c\n", i+1, j+1, symbols)
				fmt.Println(err)
				os.Exit(1)
			}

		}
	}
	room := Room{Type: roomType, Grid: grid}          //create room
	encoded, err := json.MarshalIndent(room, "", " ") //file transformation into json
	if err != nil {
		fmt.Println("Преобразование не удалось")
		os.Exit(1)
	}
	fmt.Println(string(encoded))
	roomjson := os.WriteFile(output, encoded, 0644) //file encoding check
	if roomjson != nil {
		fmt.Println("Ошибка записи файла")
		os.Exit(1)
	}

}
