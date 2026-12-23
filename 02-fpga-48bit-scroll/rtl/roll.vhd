library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;
entity roll is
port (
clk        : in  std_logic;                      -- P17  100MHz
rst        : in  std_logic;                      -- P15  高电平复位
key        : in  std_logic_vector(4 downto 0);
seg_cs     : out std_logic_vector(7 downto 0);   -- 位选，低电平有效
seg_data0  : out std_logic_vector(7 downto 0);   -- 段选组0
seg_data1  : out std_logic_vector(7 downto 0)    -- 段选组1
);
end roll;
architecture Behavioral of roll is
constant XD_MAX   : unsigned(20 downto 0) := to_unsigned(1_999_999, 21); -- 20ms消抖
constant SCAN_MAX : unsigned(17 downto 0) := to_unsigned(199_999, 18);   -- 500Hz扫描
constant ROLL_MAX : unsigned(8 downto 0)  := to_unsigned(500, 9);        -- ~1s滚动一次
signal cnt_xd     : unsigned(20 downto 0) := (others => '0');
signal cnt_scan   : unsigned(17 downto 0) := (others => '0');
signal cnt_roll   : unsigned(8 downto 0)  := (others => '0');
signal key_pulse  : std_logic_vector(1 downto 0) := "00"; -- [0]方向 [1]启停
signal state      : std_logic := '0'; -- '0'滚动 '1'停止
signal pos        : std_logic := '0'; -- '0'向右 '1'向左
signal phone      : std_logic_vector(47 downto 0) := x"157692181630";
signal dig_sel    : unsigned(2 downto 0) := "000";
signal current_digit : std_logic_vector(3 downto 0);
signal seg7       : std_logic_vector(7 downto 0);
signal scan_tick  : std_logic := '0';
signal roll_tick  : std_logic := '0';
begin
--============== 按键消抖 + 单脉冲 ==============
process(clk)
begin
if rising_edge(clk) then
if key = "00000" then
cnt_xd <= (others => '0');
elsif cnt_xd /= XD_MAX then
cnt_xd <= cnt_xd + 1;
end if;
key_pulse <= "00";
if cnt_xd = XD_MAX then
if key(0) = '0' then key_pulse(0) <= '1'; end if;  -- 中心键 → 切换方向
if key(2) = '0' then key_pulse(1) <= '1'; end if;  -- 右键   → 暂停/继续
end if;
end if;
end process;
--============== 状态控制 ==============
process(clk)
begin
if rising_edge(clk) then
if rst = '1' then                     -- 高电平复位
state <= '0';
pos   <= '0';
phone <= x"157692181630";
else
if key_pulse(0) = '1' then
pos <= not pos;
end if;
if key_pulse(1) = '1' then
state <= not state;
end if;
end if;
end if;
end process;
--============== 500Hz 扫描时钟 ==============
process(clk)
begin
if rising_edge(clk) then
if cnt_scan = SCAN_MAX then
cnt_scan  <= (others => '0');
scan_tick <= '1';
else
cnt_scan  <= cnt_scan + 1;
scan_tick <= '0';
end if;
end if;
end process;
--============== ~1Hz 滚动时钟 ==============
process(clk)
begin
if rising_edge(clk) then
if scan_tick = '1' then
if state = '0' then
if cnt_roll = ROLL_MAX then
cnt_roll  <= (others => '0');
roll_tick <= '1';
else
cnt_roll  <= cnt_roll + 1;
roll_tick <= '0';
end if;
else
cnt_roll  <= (others => '0');
roll_tick <= '0';
end if;
else
roll_tick <= '0';
end if;
end if;
end process;
--============== 号码滚动 ==============
process(clk)
begin
if rising_edge(clk) then
if roll_tick = '1' then
if pos = '0' then
phone <= phone(43 downto 0) & phone(47 downto 44); -- 向右
else
phone <= phone(3 downto 0) & phone(47 downto 4);   -- 向左
end if;
end if;
end if;
end process;
--============== 动态扫描 ==============
process(clk)
begin
if rising_edge(clk) then
if scan_tick = '1' then
dig_sel <= dig_sel + 1;   -- unsigned 自动回绕
end if;
end if;
end process;
seg_cs <= not std_logic_vector(shift_left(unsigned'("00000001"), to_integer(dig_sel)));
current_digit <= phone(47 downto 44) when dig_sel = "000" else
phone(43 downto 40) when dig_sel = "001" else
phone(39 downto 36) when dig_sel = "010" else
phone(35 downto 32) when dig_sel = "011" else
phone(31 downto 28) when dig_sel = "100" else
phone(27 downto 24) when dig_sel = "101" else
phone(23 downto 20) when dig_sel = "110" else
phone(19 downto 16);
--============== 7段译码（共阴） ==============
process(clk)
begin
if rising_edge(clk) then
if unsigned(current_digit) <= 9 then
case current_digit is
when x"0" => seg7 <= "11111100";
when x"1" => seg7 <= "01100000";
when x"2" => seg7 <= "11011010";
when x"3" => seg7 <= "11110010";
when x"4" => seg7 <= "01100110";
when x"5" => seg7 <= "10110110";
when x"6" => seg7 <= "10111110";
when x"7" => seg7 <= "11100000";
when x"8" => seg7 <= "11111110";
when x"9" => seg7 <= "11110110";
when others => seg7 <= "00000000";
end case;
else
seg7 <= "00000000";
end if;
end if;
end process;
seg_data0 <= seg7;
seg_data1 <= seg7;
end Behavioral;
